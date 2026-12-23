import matplotlib.pyplot as plt
import pandas as pd

data = pd.read_csv("prices.csv", index_col="step")

plt.plot(data)
plt.savefig("prices.png")