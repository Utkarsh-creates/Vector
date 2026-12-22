import vector

print("Available API:", vector.__all__)

db = vector.Collection(3)

id1 = db.add([1.0, 0.0, 0.0])
id2 = db.add([0.0, 1.0, 0.0])

print("Collection size:", db.size)
print("First record:", db.get(id1))

results = db.search(
    [1.0, 0.0, 0.0],
    2,
    vector.Metric.EUCLIDEAN
)

for result in results:
    print("ID:", result.id, "Distance:", result.distance)

assert db.size == 2
assert len(results) == 2

print("VECTOR wheel smoke test passed!")