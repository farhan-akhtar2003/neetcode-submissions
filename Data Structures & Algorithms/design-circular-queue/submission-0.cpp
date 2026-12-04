class MyCircularQueue {
   public:
    // NOTE: in circular queue its not i=0 and i=n-1 the front and rear ele .
    // Its First inned element is at front and the last inned element is at rear
    // its follows FIFO .
    vector<int> ll;
    int size;
    int front, rear;

    MyCircularQueue(int k) {
        ll = vector<int>(k + 1);
        size = k + 1;
        front = 0;
        rear = 0;
    }

    bool enQueue(int value) {
        if (isFull()) return false;

        ll[rear] = value;  // add value per rear, FIFO so last element will be at always rear
        rear = (rear + 1) % size;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;

        ll[front] = 0;  // FIFO so fornt will be deleted and increased by 1 to second inned elements
        front = (front + 1) % size;
        return true;
    }

    int Front() {
        if (isEmpty()) return -1;
        return ll[front];
    }

    int Rear() {
        if (isEmpty()) return -1;
        return ll[(rear - 1 + size) % size];
    }

    bool isEmpty() { return front == rear; }  // both idx same

    bool isFull() { return (rear + 1) % size == front; }  // next of rear == front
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