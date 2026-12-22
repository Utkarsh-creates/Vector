JSONL import
============

JSONL input consists of one JSON object per line. Each object contains an
``embedding`` array and may contain an ``id``.

When an identifier is present, the importer preserves it. When it is absent,
VECTOR assigns an identifier.

Python entry point: ``vector.import_jsonl``.
