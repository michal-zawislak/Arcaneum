export module arcaneum.domain:folder_name;

import std;
import :title;

export namespace arcaneum::domain {

class FolderName {
public:
    [[nodiscard]] static FolderName forTitle(const Title& title);

    [[nodiscard]] const std::string& text() const noexcept { return text_; }

private:
    explicit FolderName(std::string text) noexcept;

    std::string text_;
};

}  // namespace arcaneum::domain
