# Logos Whistleblower App

LP-0017 Basecamp app: upload a document to Logos Storage, broadcast the CID + metadata over Logos Delivery, and hand off CIDs for LEZ batch anchoring.

## Layout
- `modules/whistleblower`: Basecamp core module.
- `plugins/whistleblower_ui`: QML app.
- `src/generated`: verified Storage/Delivery wrappers copied from Stash/Scorched reference apps.
- `registry`: SPEL registry program skeleton.
- `tools/whistleblower-anchor`: standalone batch anchor CLI.

## Verify repository structure
```bash
python3 scripts/verify-artifact.py
```

## Build in a Logos dev shell
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
```
