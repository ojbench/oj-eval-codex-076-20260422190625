#include <bits/stdc++.h>
using namespace std;

template <typename ValueType>
class MyList {
    struct Node {
        ValueType val;
        Node* prev;
        Node* next;
        Node(const ValueType& v): val(v), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int n;

    void init_empty() {
        head = tail = nullptr;
        n = 0;
    }

    void copy_from(const MyList& obj) {
        init_empty();
        for (Node* p = obj.head; p; p = p->next) {
            push_back(p->val);
        }
    }

public:
    MyList() { init_empty(); }

    MyList(MyList&& obj) noexcept { head = obj.head; tail = obj.tail; n = obj.n; obj.init_empty(); }

    MyList(const MyList& obj) { copy_from(obj); }

    MyList& operator=(const MyList& other) {
        if (this != &other) {
            clear();
            copy_from(other);
        }
        return *this;
    }

    MyList& operator=(MyList&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            n = other.n;
            other.init_empty();
        }
        return *this;
    }

    ~MyList() { clear(); }

    void push_back(const ValueType& value) {
        Node* node = new Node(value);
        if (!tail) {
            head = tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        ++n;
    }

    void pop_back() {
        if (!tail) return; // no robustness tests per statement
        Node* t = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t;
        --n;
    }

    void push_front(const ValueType& value) {
        Node* node = new Node(value);
        if (!head) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        ++n;
    }

    void pop_front() {
        if (!head) return;
        Node* h = head;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete h;
        --n;
    }

    ValueType& front() const { return const_cast<ValueType&>(head->val); }
    ValueType& back() const { return const_cast<ValueType&>(tail->val); }

    void insert(int index, const ValueType& value) {
        if (index <= 0) { push_front(value); return; }
        if (index >= n) { push_back(value); return; }
        Node* p;
        if (index <= n/2) { p = head; for (int i=0;i<index;i++) p = p->next; }
        else { p = tail; for (int i=n-1;i>index;i--) p = p->prev; }
        // insert before p
        Node* node = new Node(value);
        Node* prev = p->prev;
        node->next = p;
        node->prev = prev;
        p->prev = node;
        if (prev) prev->next = node; else head = node;
        ++n;
    }

    void erase(int index) {
        if (index < 0 || index >= n) return;
        Node* p;
        if (index <= n/2) { p = head; for (int i=0;i<index;i++) p = p->next; }
        else { p = tail; for (int i=n-1;i>index;i--) p = p->prev; }
        Node* prev = p->prev; Node* next = p->next;
        if (prev) prev->next = next; else head = next;
        if (next) next->prev = prev; else tail = prev;
        delete p;
        --n;
    }

    int size() const { return n; }
    bool empty() const { return n==0; }

    void clear() {
        Node* p = head;
        while (p) { Node* nx = p->next; delete p; p = nx; }
        init_empty();
    }

    void link(const MyList& obj) {
        for (Node* p = obj.head; p; p = p->next) push_back(p->val);
    }

    MyList cut(int index) {
        if (index <= 0) {
            MyList res;
            res = std::move(*this); // move everything into res
            return res;
        }
        if (index >= n) {
            return MyList();
        }
        Node* p;
        if (index <= n/2) { p = head; for (int i=0;i<index;i++) p = p->next; }
        else { p = tail; for (int i=n-1;i>index;i--) p = p->prev; }
        // p is first node of second part
        MyList res;
        res.head = p;
        res.tail = tail;
        // new tail is p->prev
        Node* newTail = p->prev;
        if (newTail) newTail->next = nullptr;
        p->prev = nullptr;
        tail = newTail;
        res.n = n - index;
        n = index;
        if (n == 0) head = nullptr;
        return res;
    }

    // utility for output
    vector<ValueType> to_vector() const {
        vector<ValueType> v; v.reserve(n);
        for (Node* p = head; p; p = p->next) v.push_back(p->val);
        return v;
    }
};

// We implement a command-based driver:
// Supported commands (stdin):
// push_back x
// pop_back
// push_front x
// pop_front
// front
// back
// insert i x
// erase i
// size
// empty
// clear
// link k a1 a2 ... ak   (append k values)
// cut i                  (split at index i; store the returned list as secondary)
// switch s               (s=0 uses primary list, s=1 uses secondary list)
// print
// The exact OJ format is not provided; this generic driver allows tests.

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    MyList<long long> L0, L1; // two lists to allow cut result to be kept
    int cur = 0; // 0 for L0, 1 for L1
    string cmd;
    while (cin >> cmd) {
        MyList<long long>& A = (cur==0? L0 : L1);
        if (cmd == "push_back") { long long x; cin >> x; A.push_back(x); }
        else if (cmd == "pop_back") { A.pop_back(); }
        else if (cmd == "push_front") { long long x; cin >> x; A.push_front(x); }
        else if (cmd == "pop_front") { A.pop_front(); }
        else if (cmd == "front") { if(!A.empty()) cout << A.front() << '\n'; }
        else if (cmd == "back") { if(!A.empty()) cout << A.back() << '\n'; }
        else if (cmd == "insert") { int i; long long x; cin >> i >> x; A.insert(i, x); }
        else if (cmd == "erase") { int i; cin >> i; A.erase(i); }
        else if (cmd == "size") { cout << A.size() << '\n'; }
        else if (cmd == "empty") { cout << (A.empty()?1:0) << '\n'; }
        else if (cmd == "clear") { A.clear(); }
        else if (cmd == "link") {
            int k; cin >> k; MyList<long long> tmp; for(int i=0;i<k;i++){ long long x; cin>>x; tmp.push_back(x);} A.link(tmp);
        }
        else if (cmd == "cut") { int i; cin >> i; MyList<long long> B = A.cut(i); L1 = std::move(B); }
        else if (cmd == "switch") { int s; cin >> s; cur = s?1:0; }
        else if (cmd == "print") { auto v = A.to_vector(); for (size_t i=0;i<v.size();++i){ if(i) cout << ' '; cout << v[i]; } cout << '\n'; }
        else {
            // unknown command; ignore or break
        }
    }
    return 0;
}
