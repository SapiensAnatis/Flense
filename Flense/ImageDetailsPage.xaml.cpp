#include "pch.h"

#include "ImageDetailsPage.xaml.h"
#include "TitleBarService.h"
#if __has_include("ImageDetailsPage.g.cpp")
#include "ImageDetailsPage.g.cpp"
#endif

import std;

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::UI::Xaml::Navigation;

// To learn more about WinUI, the WinUI project structure,
// and more about our project templates, see: http://aka.ms/winui-project-info.

namespace winrt::Flense::implementation
{
    Flense::ImageDetailsViewModel ImageDetailsPage::ViewModel()
    {
        return m_viewModel;
    }

    winrt::fire_and_forget ImageDetailsPage::OnNavigatedTo(const NavigationEventArgs& e)
    {
        auto lifetime = get_strong();

        if (const auto imagePath = winrt::unbox_value_or<winrt::hstring>(e.Parameter(), L""); !imagePath.empty())
        {
            const std::filesystem::path path{std::wstring_view{imagePath}};

            m_viewModel.StatusMessage(L"Loading image: " + winrt::hstring{path.filename().wstring()});
            m_loadAsyncAction = m_viewModel.LoadImageFromTarFileAsync(imagePath);
        }
        else if (const auto engineImage =
                     winrt::unbox_value_or<winrt::Flense::DockerEngineImage>(e.Parameter(), nullptr);
                 engineImage != nullptr)
        {
            m_viewModel.StatusMessage(L"Loading image: " + engineImage.RepoTag());
            m_loadAsyncAction = m_viewModel.LoadImageFromEngineAsync(engineImage);
        }
        else
        {
            m_viewModel.StatusMessage(L"Invalid parameter passed to ImageDetailsPage.");
            co_return;
        }

        try
        {
            co_await m_loadAsyncAction;
        }
        catch (const winrt::hresult_canceled&)
        {
            if (Frame().CanGoBack() && !m_navigatedAway)
            {
                Frame().GoBack();
            }
        }

        m_loadAsyncAction = nullptr;
    }

    void ImageDetailsPage::LoadFailureBackButton_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        if (Frame().CanGoBack())
        {
            Frame().GoBack();
        }
    }

    void ImageDetailsPage::LoadFailureBackButton_Loaded(const IInspectable& sender, const RoutedEventArgs& /* e */)
    {
        // The Cancel button that may have held focus has just been hidden, so move focus somewhere useful.
        sender.as<Controls::Button>().Focus(FocusState::Programmatic);
    }

    void ImageDetailsPage::OnNavigatedFrom(const NavigationEventArgs& /* e */)
    {
        m_navigatedAway = true;

        // The title reflects the image this page is showing, so it must not outlive the navigation.
        TitleBarService::Instance().Reset();

        CancelLoading();
    }

    void ImageDetailsPage::CancelLoadingButton_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        CancelLoading();
    }

    void ImageDetailsPage::CancelLoading()
    {
        if (m_loadAsyncAction)
        {
            m_loadAsyncAction.Cancel();
        }
    }

    void ImageDetailsPage::CtrlFKeyboardAccelerator_Invoked(
        const winrt::Microsoft::UI::Xaml::Input::KeyboardAccelerator& /* sender */,
        const winrt::Microsoft::UI::Xaml::Input::KeyboardAcceleratorInvokedEventArgs& args)
    {
        this->SearchTextBox().Focus(winrt::Microsoft::UI::Xaml::FocusState::Programmatic);
        args.Handled(true);
    }
} // namespace winrt::Flense::implementation
