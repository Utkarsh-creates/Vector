
import json
import numpy as np
import pytest

import vector


# ---------------------------------------------------------
# Helpers
# ---------------------------------------------------------

def make_collection(dimension=3):
    return vector.Collection(dimension)


def write_csv(path, content):
    path.write_text(content, encoding="utf-8")
    return str(path)


def write_jsonl(path, records):
    with path.open("w", encoding="utf-8") as file:
        for record in records:
            file.write(json.dumps(record) + "\n")
    return str(path)


# ---------------------------------------------------------
# CSV tests
# ---------------------------------------------------------

def test_csv_import_with_explicit_ids(tmp_path):
    path = tmp_path / "vectors.csv"

    write_csv(
        path,
        "id,x,y,z\n"
        "42,1.0,2.0,3.0\n"
        "77,4.0,5.0,6.0\n"
    )

    db = make_collection()
    vector.import_csv(str(path), db)

    assert db.size == 2
    assert db.get(42).values == [1.0, 2.0, 3.0]
    assert db.get(77).values == [4.0, 5.0, 6.0]


def test_csv_import_with_automatic_ids(tmp_path):
    path = tmp_path / "vectors.csv"

    write_csv(
        path,
        "x,y,z\n"
        "1.0,2.0,3.0\n"
        "4.0,5.0,6.0\n"
    )

    db = make_collection()
    vector.import_csv(str(path), db)

    assert db.size == 2
    assert db.get(1).values == [1.0, 2.0, 3.0]
    assert db.get(2).values == [4.0, 5.0, 6.0]


def test_csv_rejects_dimension_mismatch(tmp_path):
    path = tmp_path / "bad_dimensions.csv"

    write_csv(
        path,
        "x,y\n"
        "1.0,2.0\n"
    )

    db = make_collection(3)

    with pytest.raises(RuntimeError):
        vector.import_csv(str(path), db)

    assert db.size == 0


def test_csv_rejects_invalid_float(tmp_path):
    path = tmp_path / "invalid.csv"

    write_csv(
        path,
        "x,y,z\n"
        "1.0,hello,3.0\n"
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_csv(str(path), db)

    assert db.size == 0


def test_csv_rejects_duplicate_ids(tmp_path):
    path = tmp_path / "duplicates.csv"

    write_csv(
        path,
        "id,x,y,z\n"
        "10,1,2,3\n"
        "10,4,5,6\n"
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_csv(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# JSONL tests
# ---------------------------------------------------------

def test_jsonl_import_with_explicit_ids(tmp_path):
    path = tmp_path / "vectors.jsonl"

    write_jsonl(
        path,
        [
            {"id": 42, "embedding": [1.0, 2.0, 3.0]},
            {"id": 77, "embedding": [4.0, 5.0, 6.0]},
        ]
    )

    db = make_collection()
    vector.import_jsonl(str(path), db)

    assert db.size == 2
    assert db.get(42).values == [1.0, 2.0, 3.0]
    assert db.get(77).values == [4.0, 5.0, 6.0]


def test_jsonl_import_with_automatic_ids(tmp_path):
    path = tmp_path / "vectors.jsonl"

    write_jsonl(
        path,
        [
            {"embedding": [1.0, 2.0, 3.0]},
            {"embedding": [4.0, 5.0, 6.0]},
        ]
    )

    db = make_collection()
    vector.import_jsonl(str(path), db)

    assert db.size == 2
    assert db.get(1).values == [1.0, 2.0, 3.0]
    assert db.get(2).values == [4.0, 5.0, 6.0]


def test_jsonl_rejects_dimension_mismatch(tmp_path):
    path = tmp_path / "bad_dimensions.jsonl"

    write_jsonl(
        path,
        [{"embedding": [1.0, 2.0]}]
    )

    db = make_collection(3)

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


def test_jsonl_rejects_invalid_json(tmp_path):
    path = tmp_path / "invalid.jsonl"
    path.write_text(
        '{"embedding": [1, 2, 3]}\n'
        '{"embedding": [1, 2, }\n',
        encoding="utf-8"
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


def test_jsonl_rejects_duplicate_ids(tmp_path):
    path = tmp_path / "duplicates.jsonl"

    write_jsonl(
        path,
        [
            {"id": 10, "embedding": [1, 2, 3]},
            {"id": 10, "embedding": [4, 5, 6]},
        ]
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# NumPy NPY tests
# ---------------------------------------------------------

def test_npy_import_float32(tmp_path):
    path = tmp_path / "vectors.npy"

    data = np.array(
        [
            [1.0, 2.0, 3.0],
            [4.0, 5.0, 6.0],
        ],
        dtype=np.float32
    )

    np.save(path, data)

    db = make_collection()
    vector.import_npy(str(path), db)

    assert db.size == 2
    assert db.get(1).values == [1.0, 2.0, 3.0]
    assert db.get(2).values == [4.0, 5.0, 6.0]


def test_npy_rejects_float64(tmp_path):
    path = tmp_path / "float64.npy"

    np.save(
        path,
        np.array([[1.0, 2.0, 3.0]], dtype=np.float64)
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


def test_npy_rejects_dimension_mismatch(tmp_path):
    path = tmp_path / "bad_dimensions.npy"

    np.save(
        path,
        np.array([[1.0, 2.0]], dtype=np.float32)
    )

    db = make_collection(3)

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


def test_npy_rejects_non_2d_array(tmp_path):
    path = tmp_path / "one_dimensional.npy"

    np.save(
        path,
        np.array([1.0, 2.0, 3.0], dtype=np.float32)
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


def test_npy_rejects_fortran_order(tmp_path):
    path = tmp_path / "fortran.npy"

    data = np.asfortranarray(
        np.array(
            [[1, 2, 3], [4, 5, 6]],
            dtype=np.float32
        )
    )

    np.save(path, data)

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# Raw F32 tests
# ---------------------------------------------------------

def test_f32_import(tmp_path):
    path = tmp_path / "vectors.f32"

    data = np.array(
        [
            [1.0, 2.0, 3.0],
            [4.0, 5.0, 6.0],
        ],
        dtype="<f4"
    )

    path.write_bytes(data.tobytes())

    db = make_collection()
    vector.import_f32(str(path), db)

    assert db.size == 2
    assert db.get(1).values == [1.0, 2.0, 3.0]
    assert db.get(2).values == [4.0, 5.0, 6.0]


def test_f32_rejects_incomplete_vector(tmp_path):
    path = tmp_path / "incomplete.f32"

    # 5 floats cannot form complete 3-dimensional vectors.
    data = np.array(
        [1.0, 2.0, 3.0, 4.0, 5.0],
        dtype="<f4"
    )

    path.write_bytes(data.tobytes())

    db = make_collection(3)

    with pytest.raises(RuntimeError):
        vector.import_f32(str(path), db)

    assert db.size == 0


def test_f32_rejects_empty_file(tmp_path):
    path = tmp_path / "empty.f32"
    path.write_bytes(b"")

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_f32(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# Cross-format ID collision tests
# ---------------------------------------------------------

@pytest.mark.parametrize(
    "extension, importer, writer",
    [
        (
            "csv",
            vector.import_csv,
            lambda path: write_csv(
                path,
                "id,x,y,z\n10,1,2,3\n"
            )
        ),
        (
            "jsonl",
            vector.import_jsonl,
            lambda path: write_jsonl(
                path,
                [{"id": 10, "embedding": [1, 2, 3]}]
            )
        ),
    ]
)
def test_import_rejects_existing_id(
    tmp_path, extension, importer, writer
):
    path = tmp_path / f"collision.{extension}"
    writer(path)

    db = make_collection()
    assert db.add([9.0, 9.0, 9.0], 10) is True

    with pytest.raises(RuntimeError):
        importer(str(path), db)

    # The original record must remain unchanged.
    assert db.size == 1
    assert db.get(10).values == [9.0, 9.0, 9.0]


# =========================================================
# ADDITIONAL EDGE-CASE TESTS
# =========================================================


# ---------------------------------------------------------
# File handling
# ---------------------------------------------------------

@pytest.mark.parametrize(
    "importer",
    [
        vector.import_csv,
        vector.import_jsonl,
        vector.import_npy,
        vector.import_f32,
    ],
)
def test_import_rejects_missing_file(tmp_path, importer):
    path = tmp_path / "does_not_exist"

    db = make_collection()

    with pytest.raises(RuntimeError):
        importer(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# Non-finite numerical values
# ---------------------------------------------------------

@pytest.mark.parametrize(
    "value",
    ["nan", "inf", "-inf"],
)
def test_csv_rejects_non_finite_values(tmp_path, value):
    path = tmp_path / "non_finite.csv"

    write_csv(
        path,
        f"x,y,z\n1.0,2.0,{value}\n"
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_csv(str(path), db)

    assert db.size == 0


@pytest.mark.parametrize(
    "value",
    [float("nan"), float("inf"), float("-inf")],
)
def test_jsonl_rejects_non_finite_values(tmp_path, value):
    path = tmp_path / "non_finite.jsonl"

    # JSON itself does not officially support NaN or Infinity.
    # Python's json.dumps emits these by default, so write the
    # literal explicitly to test parser behaviour.
    if np.isnan(value):
        number = "NaN"
    elif value > 0:
        number = "Infinity"
    else:
        number = "-Infinity"

    path.write_text(
        f'{{"embedding": [1.0, 2.0, {number}]}}\n',
        encoding="utf-8",
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


@pytest.mark.parametrize(
    "value",
    [np.nan, np.inf, -np.inf],
)
def test_npy_rejects_non_finite_values(tmp_path, value):
    path = tmp_path / "non_finite.npy"

    data = np.array(
        [[1.0, 2.0, value]],
        dtype=np.float32,
    )

    np.save(path, data)

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


@pytest.mark.parametrize(
    "value",
    [np.nan, np.inf, -np.inf],
)
def test_f32_rejects_non_finite_values(tmp_path, value):
    path = tmp_path / "non_finite.f32"

    data = np.array(
        [[1.0, 2.0, value]],
        dtype="<f4",
    )

    path.write_bytes(data.tobytes())

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_f32(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# CSV edge cases
# ---------------------------------------------------------

def test_csv_accepts_quoted_numeric_fields(tmp_path):
    path = tmp_path / "quoted.csv"

    write_csv(
        path,
        'x,y,z\n'
        '"1.0","2.0","3.0"\n'
        '"4.0","5.0","6.0"\n'
    )

    db = make_collection()

    vector.import_csv(str(path), db)

    assert db.size == 2
    assert db.get(1).values == [1.0, 2.0, 3.0]
    assert db.get(2).values == [4.0, 5.0, 6.0]


def test_csv_rejects_inconsistent_row_width(tmp_path):
    path = tmp_path / "ragged.csv"

    write_csv(
        path,
        "x,y,z\n"
        "1.0,2.0,3.0\n"
        "4.0,5.0\n"
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_csv(str(path), db)

    assert db.size == 0


def test_csv_rejects_header_only_file(tmp_path):
    path = tmp_path / "header_only.csv"

    write_csv(path, "x,y,z\n")

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_csv(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# JSONL edge cases
# ---------------------------------------------------------

def test_jsonl_rejects_missing_embedding(tmp_path):
    path = tmp_path / "missing_embedding.jsonl"

    write_jsonl(
        path,
        [{"id": 10, "values": [1.0, 2.0, 3.0]}],
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


def test_jsonl_rejects_non_numeric_embedding(tmp_path):
    path = tmp_path / "non_numeric.jsonl"

    path.write_text(
        '{"embedding": [1.0, "hello", 3.0]}\n',
        encoding="utf-8",
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


def test_jsonl_rejects_invalid_id(tmp_path):
    path = tmp_path / "invalid_id.jsonl"

    path.write_text(
        '{"id": -1, "embedding": [1.0, 2.0, 3.0]}\n',
        encoding="utf-8",
    )

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_jsonl(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# NPY edge cases
# ---------------------------------------------------------

def test_npy_rejects_truncated_file(tmp_path):
    path = tmp_path / "truncated.npy"

    np.save(
        path,
        np.array(
            [[1.0, 2.0, 3.0]],
            dtype=np.float32,
        ),
    )

    contents = path.read_bytes()

    # Remove part of the array payload.
    path.write_bytes(contents[:-4])

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


def test_npy_rejects_invalid_file(tmp_path):
    path = tmp_path / "invalid.npy"
    path.write_bytes(b"NOT A VALID NUMPY FILE")

    db = make_collection()

    with pytest.raises(RuntimeError):
        vector.import_npy(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# F32 edge cases
# ---------------------------------------------------------

def test_f32_rejects_truncated_vector(tmp_path):
    path = tmp_path / "truncated.f32"

    # One complete 3D vector plus one incomplete float.
    data = np.array(
        [1.0, 2.0, 3.0, 4.0],
        dtype="<f4",
    )

    path.write_bytes(data.tobytes())

    db = make_collection(3)

    with pytest.raises(RuntimeError):
        vector.import_f32(str(path), db)

    assert db.size == 0


# ---------------------------------------------------------
# Automatic ID continuation
# ---------------------------------------------------------

def test_npy_continues_automatic_ids(tmp_path):
    path = tmp_path / "vectors.npy"

    np.save(
        path,
        np.array(
            [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]],
            dtype=np.float32,
        ),
    )

    db = make_collection()

    first_id = db.add([9.0, 9.0, 9.0])

    vector.import_npy(str(path), db)

    assert first_id == 1
    assert db.size == 3
    assert db.get(1).values == [9.0, 9.0, 9.0]
    assert db.get(2).values == [1.0, 2.0, 3.0]
    assert db.get(3).values == [4.0, 5.0, 6.0]


def test_f32_continues_automatic_ids(tmp_path):
    path = tmp_path / "vectors.f32"

    data = np.array(
        [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]],
        dtype="<f4",
    )

    path.write_bytes(data.tobytes())

    db = make_collection()

    first_id = db.add([9.0, 9.0, 9.0])

    vector.import_f32(str(path), db)

    assert first_id == 1
    assert db.size == 3
    assert db.get(1).values == [9.0, 9.0, 9.0]
    assert db.get(2).values == [1.0, 2.0, 3.0]
    assert db.get(3).values == [4.0, 5.0, 6.0]


# ---------------------------------------------------------
# Larger dataset
# ---------------------------------------------------------

def test_npy_import_large_dataset(tmp_path):
    path = tmp_path / "large.npy"

    rng = np.random.default_rng(42)

    data = rng.random(
        (10_000, 128),
        dtype=np.float32,
    )

    np.save(path, data)

    db = vector.Collection(128)

    vector.import_npy(str(path), db)

    assert db.size == 10_000

    # Check representative records.
    assert db.get(1).values == data[0].tolist()
    assert db.get(5000).values == data[4999].tolist()
    assert db.get(10_000).values == data[9999].tolist()
