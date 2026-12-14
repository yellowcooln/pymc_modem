**Bench test only. Not an official openHop firmware release.**

This prerelease provides Test B (`v0.42.2`) for a dedicated Heltec WiFi LoRa 32 V4.2 (`heltec_v42`) running the paired Test A (`v0.42.1`). It is not a general updater, a V4/V4.3 build, or a recommended downgrade. Do not install it on production equipment.

- Browser-assisted OTA using a single pinned test tag in this fork, not the upstream stable channel.
- Application SHA-256, P-256 signed manifest and checks for the installed bootloader and partition layout. The test key is not a production trust root.
- The ZIP and named OTA download contain the same application. No factory image is included. The tag is a delivery snapshot for this test, not an upstream source release.

Based on openHop Modem `8e8e2a2356548defa6d5644347d66a334a25eee1` with local updater changes. Host testing is not a hardware qualification. No automatic rollback is promised. Bench recovery access is required.
