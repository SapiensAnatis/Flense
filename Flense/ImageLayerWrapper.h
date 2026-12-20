#pragma once

#include "ImageLayerWrapper.g.h"

import Flense.Core.ImageParsing;

namespace winrt::Flense::implementation
{
    /// <summary>
    /// WinRT wrapper around an ImageLayer object from the core project.
    /// </summary>
    struct ImageLayerWrapper : ImageLayerWrapperT<ImageLayerWrapper>
    {
        ImageLayerWrapper(::Flense::Core::ImageLayer);

        wil::single_threaded_property<winrt::hstring> Command;

        winrt::Flense::FilesystemTreeNode FilesystemChanges();
        std::uint64_t Size() const;

        void UnloadTree();

      private:
        ::Flense::Core::ImageLayer m_layer;
        winrt::Flense::FilesystemTreeNode m_filesystemChanges{nullptr};
    };
} // namespace winrt::Flense::implementation
