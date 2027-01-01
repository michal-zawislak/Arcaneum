# ADR 0008: Errors in C++

- Status: Accepted by the client on 2027-01-01
- Requirements: FR-23, FR-33, FR-58, QR-02

## Context

[architecture.md](../architecture.md), section 8, has three kinds of errors: expected failures, failures that nobody can handle, and bugs. It asks for one C++ rule before the first feature.

- Each step of the plan lists all errors of its operation, and the caller must handle each one.
- Many use cases give the errors of a value and add their own. `RenameShard` has the three errors of `Title` and four more.
- Some errors have data: `SeedNameTaken` has the ID of the other seed, `HeldBy` has the computer and the system.
- Only `Sentences` makes text from errors, and each error must have a sentence.

## Options

| Option | For | Against |
|---|---|---|
| A. Exceptions | Short code between the place of the error and the place that handles it | The interface does not show the errors, and the compiler does not see a forgotten one. |
| B. `std::expected` with one `enum` for the full domain, as in Grimoire | The simplest | An interface does not show which errors are possible. An error cannot have data. |
| **C. `std::expected` with a small error type for each value or operation** | The interface shows exactly the errors of the plan. An error can have data. The compiler finds a forgotten one. | More types. An operation with errors from different sources needs a `std::variant`. |

## Decision

Option C.

**Expected failures**

- The operation returns `std::expected<Result, Error>`.
- The errors without data are one `enum class` for each value or operation, with the names of the plan: `TitleError` has `TitleEmpty`, `TitleTooLong` and `NotUtf8`.
- An error with data is a `struct` with the name of the plan.
- An operation that also gives errors of others returns a `std::variant` of these types, for example `std::variant<TitleError, SeedNameTaken>`. `std::unexpected{title.error()}` becomes this variant without a conversion by hand.
- Who handles a variant uses `std::visit` without a general case, and a `switch` over an `enum` has no `default`. A forgotten error then stops the build.

**Failures that nobody can handle**, for example no memory: a C++ exception that only the executable catches, to write the log and to end the app.

**Bugs:** a check that is also in the release. It writes to the log and ends the app. It is not `assert`, which the release does not have. The first step that needs such a check adds it.

**Libraries:** an adapter catches the exceptions of its library and returns the errors of its port. No exception crosses a port.

## Consequences

- An operation shows its errors in its type. A new error stops the build at each place that must handle it.
- `NotUtf8` is in two types, `TitleError` and the one of `ShardText`. Both need a sentence, and it can be the same one.
- **Bad:** Grimoire has option B. After a merge, the two rules meet at the border between the two cores.
