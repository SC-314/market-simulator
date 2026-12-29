class DoubListNode():
    def __init__(self, value=0, next=None, prev=None) -> None:
        self.value = value
        self.next = next
        self.prev = prev

head = DoubListNode(0)
head.next = DoubListNode(1, None, head)

assert head.next.prev.prev == None
assert head.next.value == 1