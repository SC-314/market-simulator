import pandas as pd
import matplotlib.pyplot as plt


data = pd.read_csv("prices.csv", index_col="step")

plt.plot(data)
plt.savefig("prices.png")