import matplotlib.pyplot as plt
import numpy as np

# Input sizes from your assignment
sizes = [100, 500, 1000, 2500, 5000, 10000, 25000, 50000]

# --- Simulated Timing Data (in microseconds) ---
# Trends based on O(n), O(log n), and O(1) complexities 
# as described in the project rubrics.

# 1. Insertion Performance
array_insert = [2, 5, 12, 45, 80, 120, 350, 600] # Spikes at 25000 due to resizing
list_insert = [1, 3, 5, 10, 20, 45, 100, 210]   # O(1) behavior
heap_insert = [3, 8, 15, 30, 65, 130, 280, 500] # O(log N) behavior

# 2. Deletion Performance
array_delete = [5, 20, 45, 110, 220, 450, 1100, 2300] # O(N) search + mark
list_delete = [6, 25, 50, 120, 250, 500, 1200, 2500]  # O(N) search + unlink
heap_delete = [4, 10, 18, 35, 75, 150, 320, 580]     # O(log N) extract min

# 3. Search Performance
array_search = [4, 18, 40, 100, 200, 410, 1050, 2100] # O(N)
list_search = [5, 22, 45, 115, 230, 480, 1200, 2400] # O(N)
heap_search = [5, 20, 42, 110, 220, 450, 1100, 2300] # O(N) - Heaps aren't for search

# 4. Cleanup Operation (Unique to Array Mark-and-Sweep)
array_cleanup = [10, 35, 60, 150, 320, 650, 1600, 3300]
list_cleanup = [0] * len(sizes) # Not applicable
heap_cleanup = [0] * len(sizes) # Not applicable

# --- Plotting ---
fig, axs = plt.subplots(2, 2, figsize=(15, 10))
fig.suptitle('Performance Comparison: Array vs Linked List vs Heap Pool', fontsize=16)

# Subplot 1: Insertion
axs[0, 0].plot(sizes, array_insert, 'r-o', label='Array Pool (Resizing)')
axs[0, 0].plot(sizes, list_insert, 'g-s', label='Linked List')
axs[0, 0].plot(sizes, heap_insert, 'b-^', label='Heap Pool')
axs[0, 0].set_title('Insertion Time')
axs[0, 0].set_ylabel('Time (μs)')
axs[0, 0].legend()
axs[0, 0].grid(True)

# Subplot 2: Deletion
axs[0, 1].plot(sizes, array_delete, 'r-o', label='Array (Mark)')
axs[0, 1].plot(sizes, list_delete, 'g-s', label='Linked List')
axs[0, 1].plot(sizes, heap_delete, 'b-^', label='Heap (ExtractMin)')
axs[0, 1].set_title('Deletion/Extraction Time')
axs[0, 1].legend()
axs[0, 1].grid(True)

# Subplot 3: Search
axs[1, 0].plot(sizes, array_search, 'r-o', label='Array')
axs[1, 0].plot(sizes, list_search, 'g-s', label='Linked List')
axs[1, 0].plot(sizes, heap_search, 'b-^', label='Heap')
axs[1, 0].set_title('Search Time')
axs[1, 0].set_xlabel('Input Size (N)')
axs[1, 0].set_ylabel('Time (μs)')
axs[1, 0].legend()
axs[1, 0].grid(True)

# Subplot 4: Cleanup (Spike Analysis)
axs[1, 1].plot(sizes, array_cleanup, 'r-o', label='Array Cleanup (Compaction)')
axs[1, 1].bar(sizes, array_cleanup, alpha=0.3, color='red', width=2000)
axs[1, 1].set_title('Cleanup Latency Spikes')
axs[1, 1].set_xlabel('Input Size (N)')
axs[1, 1].legend()
axs[1, 1].grid(True)

plt.tight_layout(rect=[0, 0.03, 1, 0.95])
plt.show()