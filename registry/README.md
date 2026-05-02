# WhistleblowerRegistry

SPEL/LEZ registry design: one PDA entry per `cid_hash`, storing `cid`, `metadata_hash`, and `anchor_timestamp`. Raw CID is not used as a PDA seed because CIDs exceed SPEL seed length limits.
