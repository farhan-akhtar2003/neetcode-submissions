class Node {
   public:
    int key;
    int val;
    Node* next;
    Node* prev;

    Node(int x, int y) {
        key = x;
        val = y;
        next = nullptr;
        prev = nullptr;
    }
};

class LRUCache {
    // Maintain nodes in MRU -> LRU order.
    //
    // get(key): Move the getted/accessed node to the front (MRU).
    //
    // put(key, value): If key exists, update value and move node to front (MRU).
    // Otherwise insert a new node at front. If capacity is exceeded, remove the last node (LRU).
    //
    // Limitation of singly linked list: finding a key is O(n) and moving/removing a node requires
    // finding its previous node.
    //
    // Better DS:
    // 1. unordered_map<int, Node*> for O(1) lookup.
    // 2. Doubly linked list for O(1) insert/remove.

   private:
    int size;
    int cnt;

    unordered_map<int, Node*> mp;
    Node* head = new Node(0, 0);

   public:
    LRUCache(int capacity) {
        size = capacity;
        cnt = 0;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) return -1;

        Node* currNode = mp[key];

        if (currNode != head) {
            // cleaving prev and next of prevNode <-> currNode <-> currNode->next
            currNode->prev->next = currNode->next;
            if (currNode->next != nullptr) currNode->next->prev = currNode->prev;

            // make currNode as MRU aka HEAD
            currNode->prev = nullptr;
            currNode->next = head;
            head->prev = currNode;
            head = currNode;
        }
        return currNode->val;
    }

    void put(int key, int value) {
        if (mp.find(key) != mp.end()) {
            mp[key]->val = value;
            Node* currNode = mp[key];

            if (currNode != head) {
                // cleaving prev and next of prevNode <-> currNode <-> currNode->next
                currNode->prev->next = currNode->next;
                if (currNode->next) currNode->next->prev = currNode->prev;

                // make currNode as MRU aka HEAD
                currNode->prev = nullptr;
                currNode->next = head;
                head->prev = currNode;
                head = currNode;
            }
            return;
        }

        if (cnt < size) {
            if (cnt == 0) {  // AKA no element assign key value to HEAD
                head->key = key;
                head->val = value;
                mp[key] = head;
            } else {
                Node* newNode = new Node(key, value);
                // make newNode as MRU aka HEAD
                newNode->next = head;
                newNode->prev = nullptr;
                head->prev = newNode;
                head = newNode;
                mp[key] = newNode;
            }
            cnt++;
        } else {
            Node* ptr = head;
            // ITS O(n) here so better use head and tail from start for O(1)
            while (ptr->next != nullptr)
                ptr = ptr->next;  // ITERATE TO THE LAST ELEMENT AKA TAIL AKA LRU NODE
            // cleaving tail node prev <-> tail -> NULL

            if (ptr == head) {
                mp.erase(ptr->key);
                delete ptr;
                head = nullptr;
            } else {
                ptr->prev->next = nullptr;
                mp.erase(ptr->key);
                delete ptr;
            }

            // make newNode as MRU aka HEAD
            Node* newNode = new Node(key, value);
            newNode->next = head;
            newNode->prev = nullptr;
            if (head != nullptr) head->prev = newNode;
            head = newNode;
            mp[key] = newNode;
        }
    }
};