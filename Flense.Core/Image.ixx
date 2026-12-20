export module Flense.Core.ImageParsing:Image;

import :Filesystem;
import std;

export namespace Flense::Core
{
    class ImageLayer
    {
      public:
        ImageLayer(std::string command, FilesystemChangeTreeNodeRef filesystemChanges, std::uint64_t size)
            : m_command(std::move(command)), m_filesystemChanges(std::move(filesystemChanges)), m_size(size)
        {
        }

        [[nodiscard]] std::string_view Command() const
        {
            return m_command;
        }

        [[nodiscard]] FilesystemChangeTreeNodeRef FilesystemChanges() const
        {
            return m_filesystemChanges;
        }

        [[nodiscard]] std::uint64_t Size() const
        {
            return m_size;
        }

      private:
        std::string m_command;
        FilesystemChangeTreeNodeRef m_filesystemChanges;
        std::uint64_t m_size;
    };

    struct Image
    {
        std::optional<std::string> repoTag;
        std::vector<ImageLayer> layers;
    };

} // namespace Flense::Core
