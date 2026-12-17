# Security and data handling

Do not commit secrets, local configuration, raw vehicle captures, personal data
or device identifiers. The root ignore file covers common local paths, but every
change still requires review.

This code has no verified live ECU transport. Keep replay fixtures synthetic and
clearly labelled. The offline replay path represents stale/unavailable fields,
but current manual firmware values do not expire and may remain visible until
changed. Any future live transport must implement explicit freshness and
unavailable-state handling rather than turning missing data into plausible
readings. Vehicle connection, firmware upload and road use require separate
authorization and evidence outside this repository.
