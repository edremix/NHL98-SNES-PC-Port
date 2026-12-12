# RecompLauncher report — 1.3.0

Root portable manifest, direct ROM launch, actual INI settings and RECOMPLAUNCHER_DATA storage are retained. Root saves, settings, ROM-path cache, mods and session logs stay launcher-owned when opted in. Managed rebuild/toolchain/relaunch guards remain. Standalone startup remains compatible. Android keeps the exact upstream signed-caller save door and existing app/signing identity.

Eleven original RecompAchievements events are implemented through the pinned official SDK. See RecompAchievements.md for scope and checks. Separate RetroAchievements login is off. Original game graphics and gameplay/audio timing code are unchanged.

Validation: Windows/Android builds; JSON schema; observer and captured-state cases; controlled actual-engine goal records and series transitions; SDK Windows pipe messages; managed/standalone regressions; APK identity/signature/ROM exclusion/alignment; Windows installer ROM-selection and custom-directory checks. Engine fixtures are Casual and are not unassisted playthroughs. Production launcher/account activation and physical Android testing remain outstanding.

Remaining standards: medium — ROM-in-ZIP support (extract first); large — native Linux/macOS qualification; medium — physical-device/cloud-save/controller/TV checks; small — controller glyph presentation polish; medium — modern standalone data migration; medium — hosted achievement set approval/production account qualification; large — fully public reproducible build/CI without generated ROM-derived files. Claim the project free with GitHub at https://recomplauncher.com/dev and request Verified status after review.
