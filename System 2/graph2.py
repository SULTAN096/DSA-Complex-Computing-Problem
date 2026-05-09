import pandas as pd
import matplotlib.pyplot as plt

# ===============================
# Load CSV Data
# ===============================
df = pd.read_csv("results.csv")   # put your CSV filename here

# Separate cases
avg_df = df[df["Case"] == "Average"]
worst_df = df[df["Case"] == "Worst"]

algorithms = avg_df["Algorithm"].unique()

# ===============================
# Average Case Graph
# ===============================
plt.figure()

for algo in algorithms:
    data = avg_df[avg_df["Algorithm"] == algo]
    plt.plot(data["Size"], data["Time_ms"], marker='o', label=algo)

plt.xlabel("Input Size (n)")
plt.ylabel("Time (ms)")
plt.title("Average Case Time Complexity Comparison")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("average_case_comparison.png")
plt.close()

# ===============================
# Worst Case Graph
# ===============================
plt.figure()

for algo in algorithms:
    data = worst_df[worst_df["Algorithm"] == algo]
    plt.plot(data["Size"], data["Time_ms"], marker='o', label=algo)

plt.xlabel("Input Size (n)")
plt.ylabel("Time (ms)")
plt.title("Worst Case Time Complexity Comparison")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("worst_case_comparison.png")
plt.close()

print("Graphs saved as PNG files successfully.")
