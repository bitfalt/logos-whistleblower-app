# API

All methods return compact JSON strings.

- `initialize(configJson)` initializes persistence and, when Logos API is available, Storage/Delivery.
- `getStatus()` returns module state.
- `uploadAndBroadcast(filePath, metadataJson)` queues upload through Logos Storage; broadcast happens after `storageUploadDone`.
- `broadcastEnvelope(envelopeJson)` validates/sends an envelope over Delivery.
- `recordDeliveryMessage(messageHash, topic, base64Payload, timestampNs)` records Delivery events and dedupes envelopes.
- `drainReceived()` drains deduped received envelopes.
- `anchorBatch(envelopesJson)` appends CID/hash records to `anchor_queue.jsonl` for the batch CLI.
- `queryRegistry(cid)` returns local registry handoff status until a deployed LEZ program address is configured.
