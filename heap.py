

def heapify(arr, n, i):
    largest = i          # Root index
    left = 2 * i + 1     # Left child
    right = 2 * i + 2    # Right child

    # Check if left child exists and is greater than root
    if left < n and arr[left] > arr[largest]:
        largest = left

    # Check if right child exists and is greater than current largest
    if right < n and arr[right] > arr[largest]:
        largest = right

    # If largest is not root, swap and heapify again
    if largest != i:
        arr[i], arr[largest] = arr[largest], arr[i]
        heapify(arr, n, largest)

def heapSort(arr):
    n = len(arr)

    # STEP 1: Build a max heap
    # Start from last non-leaf node and heapify backwards
    for i in range(n//2 - 1, -1, -1):
        heapify(arr, n, i)

    # STEP 2: Extract elements from heap one by one
    for i in range(n - 1, 0, -1):
        # Move current root to end
        arr[i], arr[0] = arr[0], arr[i]

        # Heapify reduced heap
        heapify(arr, i, 0)

# ==============================
# MAIN PROGRAM
# ==============================
if __name__ == "__main__":
    arr = [12, 3, 19, 5, 7, 1, 25, 10]

    print("Original Array:")
    print(arr)

    heapSort(arr)

    print("\nSorted Array (Ascending Order):")
    print(arr)
