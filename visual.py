import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

df1 = pd.read_csv('graph1_data.csv')

plt.figure(figsize=(12, 6))
plt.plot(df1['Percentage'], df1['ExactCount'], 'b-o', label='Точное значение F_t', linewidth=2)
plt.plot(df1['Percentage'], df1['HLL_Estimate'], 'r--s', label='Оценка HLL N_t', linewidth=2)
plt.xlabel('Процент обработанного потока (%)', fontsize=12)
plt.ylabel('Количество уникальных элементов', fontsize=12)
plt.title('График №1: Сравнение точных значений и оценок HyperLogLog', fontsize=14)
plt.legend(fontsize=11)
plt.grid(True, alpha=0.3)
plt.tight_layout()
plt.savefig('graph1.png', dpi=300)
plt.show()

df2 = pd.read_csv('graph2_data.csv')

plt.figure(figsize=(12, 6))
plt.plot(df2['Percentage'], df2['Mean'], 'g-o', label='E(N_t)', linewidth=2)
plt.fill_between(df2['Percentage'], df2['Lower'], df2['Upper'], alpha=0.3, label='E(N_t) ± σ')
plt.xlabel('Процент обработанного потока (%)', fontsize=12)
plt.ylabel('Количество уникальных элементов', fontsize=12)
plt.title('График №2: Статистика оценок HyperLogLog', fontsize=14)
plt.legend(fontsize=11)
plt.grid(True, alpha=0.3)
plt.tight_layout()
plt.savefig('graph2.png', dpi=300)
plt.show()

print("Анализ точности:")
print("=" * 50)
exact = pd.read_csv('graph1_data.csv')
for idx, row in exact.iterrows():
    error = abs(row['HLL_Estimate'] - row['ExactCount']) / row['ExactCount'] * 100
    print(f"{row['Percentage']:5.1f}%: Ошибка = {error:5.2f}%")