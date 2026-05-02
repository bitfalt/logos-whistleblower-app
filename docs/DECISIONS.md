# Decisions

1. Use a SPEL LEZ registry, not direct zone SDK inscription, to provide a queryable app-level contract and IDL.
2. Keep QML thin; all Storage/Delivery/dedupe/persistence logic lives in the core module.
3. Deduplicate Delivery messages by envelope `id`, falling back to Delivery `messageHash`.
