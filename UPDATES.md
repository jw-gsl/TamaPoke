# Wi-Fi updates (1.75C)

## On the device
1. **Settings > WIFI**: the board starts a network called `TamaPoke-Setup` (password shown on its screen). Join it with your phone; a page opens (or go to `192.168.4.1`). Pick your home 2.4 GHz network, enter the password, tap Connect. The details are stored only if the connection works.
2. **Settings > UPDATE**: checks GitHub for a newer release. If one exists, tap INSTALL. The firmware is downloaded over HTTPS, its SHA-256 is checked against the release manifest, then the board restarts into it. Any failure leaves the current firmware untouched.

No GitHub token is needed on the device: the repository is public and releases are downloaded anonymously. The download URL must be under `https://github.com/jw-gsl/TamaPoke/releases/download/` (see `OTA_URL_PREFIX` in `otaupdate.h`; change it if you fork again).

## Publishing an update
1. Bump `FW_VERSION` in `TamaPoke.ino` (e.g. `"1.27"`), commit, push.
2. `git tag v1.27 && git push origin v1.27`
3. `.github/workflows/release.yml` builds the 1.75C firmware and attaches `TamaPoke-175c.bin` and `manifest.json` to a new release, using the automatic `GITHUB_TOKEN`.

On a fork, enable GitHub Actions first (Actions tab > "I understand my workflows, go ahead and enable them").

## Limits
- Only the firmware is updated, not the sprite pack in the `storage` partition.
- The first OTA-capable build, and the new partition table, must go on by USB (`tools/flash_175c.sh`).
- Updates are not cryptographically signed: the protection is HTTPS, the pinned repo path and the SHA-256. Whoever can publish a release on the repo can update your device. The Arduino bootloader has no automatic rollback, so a bad build needs a USB reflash.
