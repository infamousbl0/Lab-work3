import matplotlib.pyplot as plt

sizes = [100, 500, 1000, 2000, 5000, 10000]

selection_sort = [
    0.0002605,
    0.0060294,
    0.0242362,
    0.0957806,
    0.5790601,
    2.2697489
]

quick_sort = [
    0.0000435,
    0.000269,
    0.0006219,
    0.0013451,
    0.0037143,
    0.0085866
]

plt.figure(figsize=(10, 6))

plt.plot(sizes, selection_sort, marker='o', label='Selection Sort')
plt.plot(sizes, quick_sort, marker='o', label='Quick Sort')

plt.xlabel('Количество элементов')
plt.ylabel('Время выполнения (секунды)')
plt.title('Сравнение времени работы алгоритмов сортировки')

plt.legend()
plt.grid(True)

plt.tight_layout()
plt.savefig('sorting_graph.png', dpi=300)
plt.show()