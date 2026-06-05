# Contributing

## Development flow

1. Create a branch.
2. Make small, focused commits.
3. Run `bash scripts/check_repo.sh` before opening a pull request.
4. Do not commit secrets, build outputs, or personal WiFi/Blynk credentials.

## Coding style

- Keep hardware constants in `Config.h`.
- Keep shared runtime variables in `Globals.h/.cpp`.
- Prefer small functions with clear responsibilities.
- Use descriptive names consistent with the existing Vietnamese naming style.
- Avoid long blocking delays in the main loop.

## Pull request checklist

- [ ] Code compiles locally.
- [ ] No credentials are committed.
- [ ] Documentation is updated when behavior changes.
- [ ] Pin map is updated when wiring changes.
