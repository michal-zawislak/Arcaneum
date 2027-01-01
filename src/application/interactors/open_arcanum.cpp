module arcaneum.application;

import std;
import arcaneum.application.ports;
import arcaneum.application.use_cases;
import arcaneum.domain;

namespace arcaneum::application {

OpenArcanumInteractor::OpenArcanumInteractor(const ArcanumStore& store, BackgroundRunner& runner,
                                             ArcanumSession& session) noexcept
    : store_{store}, runner_{runner}, session_{session} {}

void OpenArcanumInteractor::execute(const std::filesystem::path& folder, Done done) {
    runner_.run([&store = store_, folder] { return store.load(folder); },
                [&session = session_, folder,
                 done = std::move(done)](std::expected<domain::Arcanum, ArcanumLoadError> loaded) mutable {
                    done(std::move(loaded).transform(
                        [&](domain::Arcanum&& arcanum) { session.open(folder, std::move(arcanum)); }));
                });
}

}  // namespace arcaneum::application
