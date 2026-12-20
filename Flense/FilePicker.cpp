
#include "pch.h"

#include "FilePicker.h"

using namespace winrt::Microsoft::Windows::Storage::Pickers;

namespace winrt::Flense::implementation
{
    winrt::Windows::Foundation::IAsyncOperation<PickFileResult> PickImageArchiveAsync(
        const winrt::Microsoft::UI::WindowId owner)
    {
        FileOpenPicker picker{owner};
        picker.CommitButtonText(L"Open Image");
        picker.SuggestedStartLocation(PickerLocationId::Downloads);
        picker.ViewMode(PickerViewMode::List);
        picker.FileTypeFilter().Append(L".tar");
        picker.FileTypeFilter().Append(L".gz");

        co_return co_await picker.PickSingleFileAsync();
    }
} // namespace winrt::Flense::implementation