// LINKED LIST APPROACH
class Node {
   public:
    int val;
    Node* next;

    Node(int x) {
        val = x;
        next = nullptr;
    }
};

class MyCircularQueue {
    // NOTE: in circular queue its not i=0 and i=n-1 the front and rear ele .
    // Its First inned element is at front and the last inned element is at rear
    // its follows FIFO .
   private:
    Node* frontNode;
    Node* rearNode;
    int size;
    int count;

   public:
    MyCircularQueue(int k) {
        size = k;
        count = 0;

        frontNode = nullptr;
        rearNode = nullptr;
    }

    bool enQueue(int value) {
        if (isFull()) return false;

        Node* node = new Node(value);
        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            rearNode->next = node;
            rearNode = node;
        }

        count++;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;

        Node* temp = frontNode;
        frontNode = frontNode->next;

        delete temp;
        count--;
        if (count == 0) rearNode = nullptr;

        return true;
    }

    int Front() {
        if (isEmpty()) return -1;

        return frontNode->val;
    }

    int Rear() {
        if (isEmpty()) return -1;

        return rearNode->val;
    }

    bool isEmpty() { return count == 0; }

    bool isFull() { return count == size; }
};

/**
 * Your MyCircularQueue object will be instantiated and called as such:
 * MyCircularQueue* obj = new MyCircularQueue(k);
 * bool param_1 = obj->enQueue(value);
 * bool param_2 = obj->deQueue();
 * int param_3 = obj->Front();
 * int param_4 = obj->Rear();
 * bool param_5 = obj->isEmpty();
 * bool param_6 = obj->isFull();
 */