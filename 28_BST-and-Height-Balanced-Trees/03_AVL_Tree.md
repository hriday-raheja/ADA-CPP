# AVL Tree Overview

Invented by Adelson-Velsky and Landis (1962), an **AVL Tree** maintains `Balance Factor = height(left) - height(right) in {-1, 0, +1}` at every node.

## Rebalancing Rotations
- **LL Case:** Single Right Rotation
- **RR Case:** Single Left Rotation
- **LR Case:** Left Rotation on left child + Right Rotation on node
- **RL Case:** Right Rotation on right child + Left Rotation on node
