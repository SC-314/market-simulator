import random

class Order():
    def __init__(self, price, id) -> None:
        self.price = price
        self.id = id

class BidOrderNode():
    def __init__(self, id=None, next=None, prev=None) -> None:
        self.id = id
        self.next = next
        self.prev = prev

orders = {}
bidOrdersHead = BidOrderNode()

bidOrder = bidOrdersHead
for i in range(100):
    order = Order(random.randint(0, 100), i)
    bidOrder.next = BidOrderNode(i, prev=bidOrder)
    orders[i] = bidOrder
    bidOrder = bidOrder.next

orders[i]