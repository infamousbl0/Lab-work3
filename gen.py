import os
import random

sizes = [100, 500, 1000, 2000, 5000, 10000]

os.makedirs("tests", exist_ok=True)

for n in sizes:
    numbers = [random.randint(-10000, 10000) for _ in range(n)]

    filename = f"tests/test{n}.txt"

    with open(filename, "w") as file:
        file.write(" ".join(map(str, numbers)))

    print(f"создан файл {filename}: {n} чисел")