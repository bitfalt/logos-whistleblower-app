# LP-0017 Whistleblower Spec

Whistleblower uploads a user-selected file to `storage_module`, broadcasts an envelope over `delivery_module`, and queues `(cid, metadata_hash)` records for permissionless LEZ registry anchoring.

Required envelope fields: `cid`, `title`, `description`, `content_type`, `size_bytes`, `timestamp`, optional `tags`.

Names: core `whistleblower`, UI `whistleblower_ui`, C++ target `whistleblower_plugin`, IID `org.logos.WhistleblowerInterface`.
