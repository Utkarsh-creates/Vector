CSV import
==========

The CSV importer reads a header row followed by numeric embedding values.
An optional first column named ``id`` (case-insensitive) can provide record
identifiers. When identifiers are absent, VECTOR assigns identifiers.

The v0.1.0 parser supports quoted fields and escaped quotes. Multiline quoted
fields are not supported.

Python entry point: ``vector.import_csv``.
