# Security and data handling

Do not commit secrets, local configuration, raw vehicle captures, personal data
or device identifiers. The root ignore file covers common local paths, but every
change still requires review.

This code has no verified live ECU transport. Keep replay fixtures synthetic and
clearly labelled. Never turn unavailable or stale inputs into plausible readings.
Vehicle connection, firmware upload and road use require separate authorization
and evidence outside this repository.
