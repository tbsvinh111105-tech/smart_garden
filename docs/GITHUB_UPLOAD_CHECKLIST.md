# GitHub Upload Checklist

Before pushing publicly:

- [ ] `Secrets.h` does not exist in the repository folder.
- [ ] `Config.h` contains only placeholders, not real credentials.
- [ ] `bash scripts/check_repo.sh` passes.
- [ ] README describes the project clearly.
- [ ] Hardware pin map is correct.
- [ ] Add demo images/videos if available.
- [ ] Add GitHub repository description and topics: `esp32`, `arduino`, `iot`, `blynk`, `smart-garden`, `embedded-cpp`.

Suggested first commands:

```bash
git init
git add .
git commit -m "Initial GitHub-ready smart garden firmware"
git branch -M main
git remote add origin <your-github-repo-url>
git push -u origin main
```
