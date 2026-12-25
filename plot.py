import matplotlib.pyplot as plt
import pandas as pd


data = pd.read_csv("prices.csv", index_col="steps")['price']

plt.plot(data)
plt.savefig("plot.png")