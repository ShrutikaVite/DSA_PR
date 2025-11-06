# =========================
# Binary Search Tree Program
# =========================

class Node:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None


class BST:
    def __init__(self):
        self.root = None

    # ============= INSERT (Handles duplicates) =============
    def insert(self, root, key):
        if root is None:
            return Node(key)

        if key < root.data:
            root.left = self.insert(root.left, key)
        elif key > root.data:
            root.right = self.insert(root.right, key)
        else:
            print(f"Duplicate value {key} not inserted!")
        return root

    # ============= SEARCH =============
    def search(self, root, key):
        if root is None or root.data == key:
            return root
        if key < root.data:
            return self.search(root.left, key)
        return self.search(root.right, key)

    # ============= MIN VALUE (Used for deletion) =============
    def minValueNode(self, node):
        current = node
        while current.left:
            current = current.left
        return current

    # ============= DELETE =============
    def delete(self, root, key):
        if root is None:
            return root

        if key < root.data:
            root.left = self.delete(root.left, key)
        elif key > root.data:
            root.right = self.delete(root.right, key)
        else:
            # Node with one or no child
            if root.left is None:
                return root.right
            elif root.right is None:
                return root.left

            # Node with 2 children
            temp = self.minValueNode(root.right)
            root.data = temp.data
            root.right = self.delete(root.right, temp.data)

        return root

    # ============= TRAVERSALS (Display Tree) =============
    def inorder(self, root):
        if root:
            self.inorder(root.left)
            print(root.data, end=" ")
            self.inorder(root.right)

    def preorder(self, root):
        if root:
            print(root.data, end=" ")
            self.preorder(root.left)
            self.preorder(root.right)

    def postorder(self, root):
        if root:
            self.postorder(root.left)
            self.postorder(root.right)
            print(root.data, end=" ")

    # ============= DEPTH OF TREE =============
    def depth(self, root):
        if root is None:
            return 0
        return 1 + max(self.depth(root.left), self.depth(root.right))

    # ============= MIRROR IMAGE =============
    def mirror(self, root):
        if root:
            root.left, root.right = root.right, root.left
            self.mirror(root.left)
            self.mirror(root.right)

    # ============= COPY TREE =============
    def copyTree(self, root):
        if root is None:
            return None
        newNode = Node(root.data)
        newNode.left = self.copyTree(root.left)
        newNode.right = self.copyTree(root.right)
        return newNode

    # ============= DISPLAY PARENT & CHILD NODES =============
    def displayParents(self, root):
        if root:
            if root.left:
                print(f"Parent: {root.data}, Left Child: {root.left.data}")
            if root.right:
                print(f"Parent: {root.data}, Right Child: {root.right.data}")
            self.displayParents(root.left)
            self.displayParents(root.right)

    # ============= DISPLAY LEAF NODES =============
    def displayLeafNodes(self, root):
        if root:
            if root.left is None and root.right is None:
                print(root.data, end=" ")
            self.displayLeafNodes(root.left)
            self.displayLeafNodes(root.right)

    # ============= LEVEL WISE DISPLAY (BFS) =============
    def levelWise(self, root):
        if root is None:
            return
        queue = [root]
        while queue:
            current = queue.pop(0)
            print(current.data, end=" ")
            if current.left:
                queue.append(current.left)
            if current.right:
                queue.append(current.right)


# ========================= MAIN MENU =========================

bst = BST()

while True:
    print("\n========= BST Operations =========")
    print("1. Insert")
    print("2. Delete")
    print("3. Search")
    print("4. Display Traversals")
    print("5. Depth of Tree")
    print("6. Mirror Image")
    print("7. Create Copy & Display")
    print("8. Display Parents and Children")
    print("9. Display Leaf Nodes")
    print("10. Display Level Wise (BFS)")
    print("11. Exit")

    choice = int(input("Enter your choice: "))

    # Insert
    if choice == 1:
        value = int(input("Enter value: "))
        bst.root = bst.insert(bst.root, value)

    # Delete
    elif choice == 2:
        value = int(input("Enter value to delete: "))
        bst.root = bst.delete(bst.root, value)

    # Search
    elif choice == 3:
        value = int(input("Enter value to search: "))
        result = bst.search(bst.root, value)
        print("Found!" if result else "Not Found")

    # Traversals
    elif choice == 4:
        print("Inorder : ", end="")
        bst.inorder(bst.root)
        print("\nPreorder: ", end="")
        bst.preorder(bst.root)
        print("\nPostorder:", end=" ")
        bst.postorder(bst.root)
        print()

    # Depth
    elif choice == 5:
        print("Depth of tree:", bst.depth(bst.root))

    # Mirror
    elif choice == 6:
        bst.mirror(bst.root)
        print("Mirror image created.")

    # Copy tree
    elif choice == 7:
        newTree = bst.copyTree(bst.root)
        print("Copied Tree (Inorder): ", end="")
        bst.inorder(newTree)
        print()

    # Parent & Child
    elif choice == 8:
        bst.displayParents(bst.root)

    # Leaf nodes
    elif choice == 9:
        print("Leaf Nodes: ", end="")
        bst.displayLeafNodes(bst.root)
        print()

    # Level wise
    elif choice == 10:
        print("Level Wise: ", end="")
        bst.levelWise(bst.root)
        print()

    elif choice == 11:
        print("Exiting...")
        break

    else:
        print("Invalid Choice!")
