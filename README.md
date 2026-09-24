# lens24f-ios

Prebuilt **iOS XCFrameworks** for the [lens24f](https://github.com/vlasentiy/lens24f) Flutter plugin.

| Framework | Purpose |
|-----------|---------|
| `Lens24.xcframework` | Card recognizer SDK (device arm64) |
| `lens24f.xcframework` | Flutter bridge (method channel, offline license, scan UI) |

## Requirements

- **Physical iOS device** — no simulator slice in this distribution.
- A valid **Lens24 offline license** for your app’s iOS bundle ID and Android application ID (see lens24f documentation).

## Versioning

Releases are tagged (`v0.0.1`, …). Use the tag that matches your **lens24f** plugin version.

## Layout

```text
Frameworks/
  Lens24.xcframework/
  lens24f.xcframework/
```

The lens24f CocoaPods integration fetches or copies these frameworks during `pod install` (see the main plugin repo).

## License

Proprietary. See [LICENSE](LICENSE). Third-party components inside the binaries may be subject to their own licenses; retain notices required by your app’s legal review.
