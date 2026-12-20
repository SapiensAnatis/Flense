#include "pch.h"

#include "FilePicker.h"
#include "ImageDetailsPage.xaml.h"
#include "ImageSelectionPage.xaml.h"
#include "LandingPage.xaml.h"

#if __has_include("LandingPage.g.cpp")
#include "LandingPage.g.cpp"
#endif

using namespace winrt;
using namespace winrt::Microsoft::UI;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::Windows::Storage::Pickers;
using namespace winrt::Windows::Foundation;

// To learn more about WinUI, the WinUI project structure,
// and more about our project templates, see: http://aka.ms/winui-project-info.

namespace winrt::Flense::implementation
{
    fire_and_forget LandingPage::OpenImageFileButton_Click(const IInspectable& sender, const RoutedEventArgs& e)
    {
        if (auto button = sender.try_as<Controls::Button>())
        {
            auto lifetime = get_strong();

            button.IsEnabled(false);

            const PickFileResult result =
                co_await PickImageArchiveAsync(button.XamlRoot().ContentIslandEnvironment().AppWindowId());

            button.IsEnabled(true);

            if (result)
            {
                Frame().Navigate(xaml_typename<Flense::ImageDetailsPage>(), box_value(result.Path()));
            }
        }
    }

    void LandingPage::SelectImageButton_Click(const IInspectable& /* sender */, const RoutedEventArgs& /* e */)
    {
        Frame().Navigate(xaml_typename<Flense::ImageSelectionPage>());
    }
} // namespace winrt::Flense::implementation
