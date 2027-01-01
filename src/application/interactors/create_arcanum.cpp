module arcaneum.application;

import std;
import arcaneum.application.ports;
import arcaneum.application.use_cases;
import arcaneum.domain;

namespace arcaneum::application {

namespace {

constexpr std::string_view kFolderForWrongName = "Arcanum";

CreateArcanum::Result createIn(ArcanumStore& store, const std::filesystem::path& folder, std::string_view name) {
    const auto title = domain::Title::from(name);
    if (!title) {
        return std::unexpected{title.error()};
    }
    if (const auto created = store.create(folder, domain::Arcanum{*title}); !created) {
        return std::unexpected{created.error()};
    }
    return {};
}

// A path made from char uses the code page of Windows, and only char8_t is always UTF-8.
std::filesystem::path pathFromUtf8(std::string_view text) {
    return std::u8string{text.begin(), text.end()};
}

}  // namespace

CreateArcanumInteractor::CreateArcanumInteractor(ArcanumStore& store, BackgroundRunner& runner) noexcept
    : store_{store}, runner_{runner} {}

void CreateArcanumInteractor::execute(std::string_view name, const std::filesystem::path& folder, Done done) {
    runner_.run([&store = store_, folder, name = std::string{name}] { return createIn(store, folder, name); },
                std::move(done));
}

std::filesystem::path CreateArcanumInteractor::proposeFolder(const std::filesystem::path& baseFolder,
                                                             std::string_view name) const {
    const auto folderName =
        domain::Title::from(name)
            .transform([](const domain::Title& title) { return domain::FolderName::forTitle(title).text(); })
            .value_or(std::string{kFolderForWrongName});
    return baseFolder / pathFromUtf8(folderName);
}

}  // namespace arcaneum::application
