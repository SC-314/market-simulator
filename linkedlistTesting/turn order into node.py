import random
random.seed(0)

class OrderNode():
    def __init__(self, price, id, prev=None, next=None) -> None:
        self.price = price
        self.id = id
        self.next = next
        self.prev = prev


def cancelOrder(id):
    orderNode = orders[id]

    orderNode.prev.next = orderNode.next

orders = {}


bidOrder = OrderNode(random.randint(1, 100), 0)
orders[0] = bidOrder

for i in range(1, 100):
    bidOrder.next = OrderNode(random.randint(1, 100), i, bidOrder)
    orders[i] = bidOrder
    bidOrder = bidOrder.next

cancelOrder(10)

orderNode = orders[0]
for i in range(20):
    print(orderNode.id)
    orderNode = orderNode.next