
import vector

db = vector.Collection(3)

id1 = db.add([1.0, 0.0, 0.0])
id2 = db.add([0.0, 1.0, 0.0])

print("Inserted IDs:", id1, id2)

# size is a property, not a method
print("Collection size:", db.size)

record = db.get(id1)
print("Retrieved:", record.values)

results = db.search(
    [1.0, 0.0, 0.0],
    2,
    vector.Metric.EUCLIDEAN
)

for result in results:
    print("ID:", result.id, "Distance:", result.distance)
