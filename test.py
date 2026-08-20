import matrixo
import numpy as np

# 1. Initialize a 3x3 Matrixo matrix
print("Initializing Matrixo...")
m = matrixo.Matrix(3, 3)

# 2. Populate some data using our C++ setters
m.set(0, 0, 1.0)
m.set(1, 1, 2.0)
m.set(2, 2, 3.0)

print(f"Value at (1,1): {m.get(1, 1)}")

# 3. Use C++ to instantly scale the data
print("Scaling matrix by 5.0 in C++...")
m.scale(5.0)

# 4. THE AURA MOVE: Cast Matrixo directly into NumPy without copying memory!
np_view = np.array(m, copy=False)

print("\nLook at that! NumPy reads Matrixo raw memory directly:")
print(np_view)
