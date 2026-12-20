#pragma once

#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Microsoft.Windows.Storage.Pickers.h>
#include <winrt/Windows.Foundation.h>

namespace winrt::Flense::implementation
{
    winrt::Windows::Foundation::IAsyncOperation<winrt::Microsoft::Windows::Storage::Pickers::PickFileResult>
    PickImageArchiveAsync(winrt::Microsoft::UI::WindowId owner);
} // namespace winrt::Flense::implementation