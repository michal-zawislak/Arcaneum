#pragma once

#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

import arcaneum.application.use_cases;
import arcaneum.domain;

namespace arcaneum::application::test {

// A fake use case gives its result when the test calls answer(), as the real one gives it after the call.
template <typename UseCase>
class Answer {
public:
    void wait(UseCase::Done done) { done_ = std::move(done); }

    void give(UseCase::Result result) {
        auto done = std::exchange(done_, nullptr);
        if (!done) {
            throw std::logic_error{"Answer: nobody waits for it"};
        }
        done(std::move(result));
    }

private:
    UseCase::Done done_;
};

class FakeCreateArcanum final : public CreateArcanum {
public:
    struct Call {
        std::string name;
        std::filesystem::path folder;

        friend bool operator==(const Call&, const Call&) = default;
    };

    void execute(std::string_view name, const std::filesystem::path& folder, Done done) override {
        calls_.push_back({.name = std::string{name}, .folder = folder});
        answer_.wait(std::move(done));
    }

    [[nodiscard]] std::filesystem::path proposeFolder(const std::filesystem::path& baseFolder,
                                                      std::string_view name) const override {
        return baseFolder / "proposed" / std::u8string{name.begin(), name.end()};
    }

    [[nodiscard]] const std::vector<Call>& calls() const { return calls_; }
    void answer(Result result) { answer_.give(std::move(result)); }

private:
    std::vector<Call> calls_;
    Answer<CreateArcanum> answer_;
};

class FakeOpenArcanum final : public OpenArcanum {
public:
    void execute(const std::filesystem::path& folder, Done done) override {
        folders_.push_back(folder);
        answer_.wait(std::move(done));
    }

    [[nodiscard]] const std::vector<std::filesystem::path>& folders() const { return folders_; }
    void answer(Result result) { answer_.give(std::move(result)); }

private:
    std::vector<std::filesystem::path> folders_;
    Answer<OpenArcanum> answer_;
};

class FakeGetArcanum final : public GetArcanum {
public:
    void setName(std::string_view name) { name_ = name; }

    [[nodiscard]] Result execute() const override {
        return {.name = domain::Title::from(name_).value(), .folder = "the folder of the open arcanum"};
    }

private:
    std::string name_ = "Drowned Coast";
};

}  // namespace arcaneum::application::test
