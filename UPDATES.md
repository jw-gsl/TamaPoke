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

## Sprite updates (included in the same update)
Settings > UPDATE checks the firmware **and** the Pokemon pictures together; INSTALL updates both (sprites first, firmware last, then it restarts).

How the sprite part works:
1. The board downloads `sprites.txt` from the latest release (every file's name, size and SHA-256).
2. It hashes the files it already has and works out which are missing or different.
3. It downloads only those, one at a time, from `tools/sdcard/mons` in this repo at the release's tag (`raw.githubusercontent.com`, HTTPS, pinned to this repo).
4. Each file is written under a temporary name, checked against its SHA-256, then swapped in. A failed download keeps the old file, and running it again carries on where it stopped.

To publish new or changed sprites: pack them into `tools/sdcard/mons` (and rerun `tools/make_thumbs.py` for `thumbs.bin`), commit, push, then tag a release as usual. The release workflow generates `sprites.txt` itself.

Needs about the new files' size free in the sprite store (28.5 MB; 17.5 MB used by the full set).
