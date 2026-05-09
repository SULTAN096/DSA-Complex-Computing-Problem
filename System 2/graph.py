import pandas as pd
import matplotlib.pyplot as plt

# Load CSV
df = pd.read_csv("results.csv")

algorithms = df["Algorithm"].unique()

# Generate one graph per algorithm
for algo in algorithms:
    algo_data = df[df["Algorithm"] == algo]

    avg = algo_data[algo_data["Case"] == "Average"]
    worst = algo_data[algo_data["Case"] == "Worst"]

    plt.figure()
    plt.plot(avg["Size"], avg["Time_ms"], marker='o', label="Average Case")
    plt.plot(worst["Size"], worst["Time_ms"], marker='o', label="Worst Case")

    plt.xlabel("Input Size (n)")
    plt.ylabel("Time (ms)")
    plt.title(f"{algo} Time Complexity Comparison")
    plt.legend()
    plt.grid(True)
    plt.tight_layout()

    plt.savefig(f"{algo}_comparison.png")
    plt.close()

print("All 6 comparison graphs saved successfully.")
