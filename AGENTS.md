# AGENTS.md — Instructions for AI Coding Agents

AutoGuard is an educational automotive ECU network simulator written in C11. The owner is learning automotive embedded systems through this project.

## Code and architecture

- Core application logic must remain in C (C11).
- Maintain a simple modular architecture (see `docs/architecture.md`).
- Prioritize readable and understandable code.
- Avoid unnecessary abstractions and boilerplate.
- Do not introduce unnecessary dependencies.
- Keep platform-specific implementations isolated from application logic.
- Preserve existing public interfaces unless changes are justified.
- Update documentation when architectural decisions change.

## Scope

- Implement only the features requested in the current PR.
- Do not create automated unit tests or integration test files unless explicitly requested.
- Do not introduce testing frameworks.
- Do not configure CI/CD pipelines or GitHub Actions.
- Do not introduce Docker unless explicitly requested.
- Fault injection and scenario simulation are core application features and may be implemented in later PRs. They must not require a separate automated testing framework.

## Safety and honesty

- Never silently change safety thresholds or timing assumptions (`include/common/config.h`).
- Never claim production-grade safety or standards certification (AUTOSAR, MISRA C, ISO 26262, ISO/SAE 21434).
- Report actual execution results rather than fabricated results.

## Verification

- Compile and manually execute the application before reporting completion:
  ```bash
  cmake -S . -B build
  cmake --build build
  ./build/autoguard
  ```
- Fix compiler errors and relevant warnings.

## Git

- Create exactly one Git commit per PR unless explicitly instructed otherwise.
- Never overwrite or discard unrelated user changes.
- Never push, pull, fetch, merge, rebase or create remote pull requests.
- All remote Git operations are performed manually by the project owner.

## Communication

- Explain important design decisions and unfamiliar C concepts.
