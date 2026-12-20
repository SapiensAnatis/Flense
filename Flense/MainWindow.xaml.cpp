#include "pch.h"

#include "DialogService.h"
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

#include "AboutDialog.xaml.h"
#include "AppVersion.h"
#include "FilePicker.h"
#include "resource.h"
#include "winrt/Flense.h"

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::UI::Xaml::Navigation;

// To learn more about WinUI, the WinUI project structure,
// and more about our project templates, see: http://aka.ms/winui-project-info.

namespace winrt::Flense::implementation
{
    void MainWindow::InitializeComponent()
    {
        MainWindowT::InitializeComponent();
        ExtendsContentIntoTitleBar(true);
        SetTitleBar(AppTitleBar());

        // Set Alt+Tab and Task Manager icons
        const auto handle = GetModuleHandleW(nullptr);
        const auto icon = static_cast<HICON>(
            LoadImageW(handle, MAKEINTRESOURCEW(IDI_APPICON), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE | LR_SHARED));

        if (icon)
        {
            AppWindow().SetIcon(winrt::Microsoft::UI::GetIconIdFromIcon(icon));
        }

#if defined(_DEBUG)
        AppMenuBar().Items().Append(winrt::Flense::DeveloperMenuBarItem());
#endif

        auto& dialogService = DialogService::Instance();
        dialogService.SetWindow(*this);
    }

    winrt::Flense::TitleBarService MainWindow::TitleBarService()
    {
        return winrt::Flense::TitleBarService::Instance();
    }

    fire_and_forget MainWindow::OpenArchive_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        auto lifetime = get_strong();

        const winrt::Microsoft::Windows::Storage::Pickers::PickFileResult result =
            co_await PickImageArchiveAsync(AppWindow().Id());

        if (result)
        {
            co_await NavigateWithConfirmation([this, result] {
                rootFrame().Navigate(xaml_typename<Flense::ImageDetailsPage>(), box_value(result.Path()));
            });
        }
    }

    fire_and_forget MainWindow::OpenImageList_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        if (rootFrame().Content().try_as<winrt::Flense::ImageSelectionPage>())
        {
            // Nothing to do
            co_return;
        }

        auto lifetime = get_strong();

        co_await NavigateWithConfirmation(
            [this] { rootFrame().Navigate(xaml_typename<Flense::ImageSelectionPage>()); });
    }

    void MainWindow::Exit_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        Application::Current().Exit();
    }

    void MainWindow::RootFrame_Navigated(const IInspectable& /* sender */, const NavigationEventArgs& /* e */)
    {
        AppTitleBar().IsBackButtonVisible(rootFrame().CanGoBack());
    }

    winrt::fire_and_forget MainWindow::AppTitleBar_BackRequested(const Controls::TitleBar& /* sender */,
                                                                 const IInspectable& /* args */)
    {
        if (!rootFrame().CanGoBack())
        {
            co_return;
        }

        auto lifetime = get_strong();

        co_await NavigateWithConfirmation([this] { rootFrame().GoBack(); });
    }

    winrt::fire_and_forget MainWindow::About_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        Flense::AboutDialog dialog;

        auto discard = co_await DialogService::Instance().ShowAsync(dialog);
    }

    winrt::fire_and_forget MainWindow::ReportABug_Click(const winrt::Windows::Foundation::IInspectable& /* sender */,
                                                        const winrt::Microsoft::UI::Xaml::RoutedEventArgs& /* e */)
    {
        static const hstring WindowsVersion = [] {
            using winrt::Windows::System::Profile::AnalyticsInfo;

            const std::string version = winrt::to_string(AnalyticsInfo::VersionInfo().DeviceFamilyVersion());

            std::uint64_t packed = 0;
            const auto [ptr, ec] =
                std::from_chars(std::to_address(version.begin()), std::to_address(version.end()), packed);

            if (ec != std::errc{})
            {
                return hstring(L"Unknown");
            }

            return hstring(std::format(L"{}.{}.{}.{}", (packed >> 48) & 0xFFFF, (packed >> 32) & 0xFFFF,
                                       (packed >> 16) & 0xFFFF, packed & 0xFFFF));
        }();

        const std::wstring url = std::format(L"https://github.com/SapiensAnatis/Flense/issues/"
                                             L"new?template=bug_report.yml&app-version={}&os-version={}",
                                             GetAppVersionString(), WindowsVersion);

        std::optional<hstring> error;

        try
        {
            const bool launched =
                co_await winrt::Windows::System::Launcher::LaunchUriAsync(winrt::Windows::Foundation::Uri{url});

            if (!launched)
            {
                error = L"No app was available to open the link.";
            }
        }
        catch (const hresult_error& ex)
        {
            error = ex.message();
        }
        catch (...)
        {
            error = L"Unknown error";
        }

        if (error)
        {
            Controls::ContentDialog dialog;
            dialog.Title(box_value(L"Couldn't open browser"));
            dialog.Content(box_value(*error));
            dialog.CloseButtonText(L"OK");

            co_await DialogService::Instance().ShowAsync(dialog);
        }
    }

    template <typename TNavigateFunc>
    winrt::Windows::Foundation::IAsyncAction MainWindow::NavigateWithConfirmation(TNavigateFunc func)
    {
        const auto removeImageDetailsPageFromBackStack = [this] {
            // Don't allow navigating back to a details page that has been closed - we don't use page caching so this
            // will parse the image again from scratch which is potentially surprising / confusing

            auto backStack = rootFrame().BackStack();
            if (backStack.Size() > 0 && backStack.GetAt(backStack.Size() - 1).SourcePageType().Name ==
                                            xaml_typename<Flense::ImageDetailsPage>().Name)
            {
                backStack.RemoveAtEnd();
            }
        };

        auto detailsPage = rootFrame().Content().try_as<winrt::Flense::ImageDetailsPage>();
        if (!detailsPage || detailsPage.ViewModel().HasFailed())
        {
            // Not on details page or on error screen of details page

            func();

            removeImageDetailsPageFromBackStack();

            co_return;
        }

        Controls::ContentDialog dialog;
        dialog.Title(box_value(L"Close image analysis?"));
        dialog.Content(box_value(L"You'll have to re-open this image to see these results again."));
        dialog.PrimaryButtonText(L"Close");
        dialog.CloseButtonText(L"Cancel");
        dialog.DefaultButton(Controls::ContentDialogButton::Primary);

        const auto result = co_await DialogService::Instance().ShowAsync(dialog);

        if (result && result.Value() == Controls::ContentDialogResult::Primary)
        {
            func();

            removeImageDetailsPageFromBackStack();
        }
    }

} // namespace winrt::Flense::implementation
