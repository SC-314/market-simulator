I have an engine where sell and buy orders can be made and those order affect the orderbook by
filling limit orders and placing limit orders, to generate the simulated stock price, I combined
market and limit orders and randomly chose both, the quantity is uniformly distributed and the price
is a normal centred around the bid-ask centre.

Graph of the centre price between bid and price
![alt text](plot.png)

CSV with the best bid, price, and best ask

```
steps,bestBid,price,BestAsk
0,100,100,100
1,100,100,100
...
25,100,100,100
26,80.66,87.48,94.3
27,98.6,98.67,98.75
28,98.75,98.75,98.76
```