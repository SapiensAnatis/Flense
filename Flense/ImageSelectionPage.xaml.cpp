#include "pch.h"

#include "ImageSelectionPage.xaml.h"
#if __has_include("ImageSelectionPage.g.cpp")
#include "ImageSelectionPage.g.cpp"
#endif

import std;

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::UI::Xaml::Input;

// To learn more about WinUI, the WinUI project structure,
// and more about our project templates, see: http://aka.ms/winui-project-info.

namespace winrt::Flense::implementation
{
    fire_and_forget ImageSelectionPage::OnNavigatedTo(const Navigation::NavigationEventArgs& /* e */)
    {
        m_navigatedAway = false;

        auto lifetime = get_strong();

        bool cancelled = false;

        try
        {
            m_pendingCoroutine = ViewModel().LoadImageList();
            co_await m_pendingCoroutine;
        }
        catch (const winrt::hresult_canceled&)
        {
            cancelled = true;
        }

        m_pendingCoroutine = nullptr;

        if (m_navigatedAway)
        {
            co_return;
        }

        if (cancelled && Frame().CanGoBack())
        {
            Frame().GoBack();
        }
        else if (!cancelled)
        {
            // Assume the user is about to select and export an image, so start waking up the engine from Resource Saver
            // in the background
            try
            {
                m_pendingCoroutine = ViewModel().WakeUpDockerEngine();
                co_await m_pendingCoroutine;
            }
            catch (...) // NOLINT(bugprone-empty-catch)
            {
                // Ignore errors (this is a fire_and_forget so they would crash the process)
                // Also not critical that this works as it's a hedge against a slow first export, not critical
                // functionality
            }
        }
    }

    void ImageSelectionPage::OnNavigatedFrom(const Navigation::NavigationEventArgs& /* e */)
    {
        m_navigatedAway = true;
        CancelLoading();
    }

    void ImageSelectionPage::CancelLoadingButton_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        CancelLoading();
    }

    void ImageSelectionPage::CancelLoading()
    {
        if (m_pendingCoroutine)
        {
            m_pendingCoroutine.Cancel();
        }
    }

    void ImageSelectionPage::SelectImage(const winrt::Flense::DockerEngineImage& image)
    {
        Frame().Navigate(xaml_typename<Flense::ImageDetailsPage>(), box_value(image));
    }

    void ImageSelectionPage::ImageList_ItemInvoked(const Controls::ItemsView& /* sender */,
                                                   const Controls::ItemsViewItemInvokedEventArgs& args)
    {
        SelectImage(args.InvokedItem().as<Flense::DockerEngineImage>());
    }

    void ImageSelectionPage::ImageList_SelectionChanged(const Controls::ItemsView& sender,
                                                        const Controls::ItemsViewSelectionChangedEventArgs& /* args */)
    {
        // This can be called mid-load in which case OpenImageButton returns nullptr and the below would crash
        if (const auto button = OpenImageButton())
        {
            button.IsEnabled(sender.SelectedItem() != nullptr);
        }
    }

    void ImageSelectionPage::OpenImageButton_Loaded(const winrt::Windows::Foundation::IInspectable& /* sender */,
                                                    const RoutedEventArgs& /* e */)
    {
        OpenImageButton().IsEnabled(ImageList().SelectedItem() != nullptr);
    }

    void ImageSelectionPage::OpenImageButton_Click(const winrt::Windows::Foundation::IInspectable& /* sender */,
                                                   const RoutedEventArgs& /* e */)
    {
        if (const auto selectedItem = ImageList().SelectedItem())
        {
            SelectImage(selectedItem.as<Flense::DockerEngineImage>());
        }
    }

    void ImageSelectionPage::LoadFailureBackButton_Loaded(const winrt::Windows::Foundation::IInspectable& sender,
                                                          const RoutedEventArgs& /* e */)
    {
        // The Cancel button that may have held focus has just been hidden, so move focus somewhere useful.
        sender.as<Controls::Button>().Focus(FocusState::Programmatic);
    }

    void ImageSelectionPage::CancelButton_Click(const winrt::Windows::Foundation::IInspectable& /* sender */,
                                                const RoutedEventArgs& /* e */)
    {
        if (Frame().CanGoBack())
        {
            Frame().GoBack();
        }
    }

    void ImageSelectionPage::CtrlFKeyboardAccelerator_Invoked(const KeyboardAccelerator& /* sender */,
                                                              const KeyboardAcceleratorInvokedEventArgs& args)
    {
        ImageSearchBox().Focus(FocusState::Programmatic);
        args.Handled(true);
    }
} // namespace winrt::Flense::implementation
