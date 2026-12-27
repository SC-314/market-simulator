import matplotlib.pyplot as plt
import pandas as pd


data = pd.read_csv("prices.csv", index_col="steps")['price'].iloc[2000:]

plt.plot(data)
plt.savefig("plot.png")