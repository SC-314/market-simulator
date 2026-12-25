import matplotlib.pyplot as plt
import pandas as pd

data = pd.read_csv("prices.csv", index_col="step")

plt.title("basic stochastic process")
plt.ylabel("price")
plt.xlabel("steps")
plt.plot(data)
plt.savefig("prices.png")