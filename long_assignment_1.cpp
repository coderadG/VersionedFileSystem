#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <algorithm>
#include <utility>
#include <sstream>
using namespace std;
// Example TreeNode definition
struct TreeNode {
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp; // null if not snapshot
    TreeNode* parent;
    vector<TreeNode*> children;
    TreeNode(int id, string c = "", string msg = "")
        : version_id(id), content(c), message(msg),
          created_timestamp(time(nullptr)), snapshot_timestamp(0),
          parent(nullptr) {}
};
// Node for chaining in HashMap
struct HashMapNode {
    int key;
    TreeNode* value;
    HashMapNode* next;

    HashMapNode(int k, TreeNode* v) : key(k), value(v), next(nullptr) {}
};
// HASHMAP
class HashMap {
private:
    HashMapNode** table;  // array of linked lists (buckets)
    int capacity;         // total number of buckets
    int size;             // current number of elements

    // Simple hash function for integer keys
    int hashFunction(int key) const {
        return abs(key) % capacity;
    }

    // Rehash (double capacity when load factor > 0.75)
    void rehash() {
        HashMapNode** oldTable = table;
        int oldCapacity = capacity;

        capacity *= 2;
        table = new HashMapNode*[capacity]();
        size = 0;

        for (int i = 0; i < oldCapacity; i++) {
            HashMapNode* current = oldTable[i];
            while (current != nullptr) {
                HashMapNode* next = current->next;
                insert(current->key, current->value);
                delete current;
                current = next;
            }
        }
        delete[] oldTable;
    }

public:
    HashMap(int initialCapacity = 16) {
        capacity = initialCapacity;
        size = 0;
        table = new HashMapNode*[capacity]();
    }

    ~HashMap() {
        for (int i = 0; i < capacity; i++) {
            HashMapNode* current = table[i];
            while (current != nullptr) {
                HashMapNode* toDelete = current;
                current = current->next;
                delete toDelete;
            }
        }
        delete[] table;
    }

    void insert(int key, TreeNode* value) {
        if ((double)size / capacity > 0.75) {
            rehash();
        }

        int index = hashFunction(key);
        HashMapNode* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                current->value = value; // update
                return;
            }
            current = current->next;
        }

        HashMapNode* newNode = new HashMapNode(key, value);
        newNode->next = table[index];
        table[index] = newNode;
        size++;
    }
    TreeNode* get(int key) const {
        int index = hashFunction(key);
        HashMapNode* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        return nullptr; // not found
    }
    bool remove(int key) {
        int index = hashFunction(key);
        HashMapNode* current = table[index];
        HashMapNode* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) {
                    table[index] = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                size--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
};
// file structure
struct File {
    string name;
    TreeNode* root;
    TreeNode* active_version;
    HashMap version_map;   // your custom HashMap
    int total_versions;
    time_t last_modified;

    File(string fname) : name(fname), version_map(16) {
        root = new TreeNode(0, "", "Initial snapshot");
        root->snapshot_timestamp = time(nullptr);
        active_version = root;
        total_versions = 1;
        last_modified = time(nullptr);
        version_map.insert(0, root);
    }
};
    // hashmap for filename lookup 
    // Node for chaining in HashMapString
struct HashMapStringNode {
    string key;
    File* value;
    HashMapStringNode* next;

    HashMapStringNode(const string& k, File* v) : key(k), value(v), next(nullptr) {}
};

class HashMapString {
private:
    HashMapStringNode** table;  // array of linked lists (buckets)
    int capacity;               // total number of buckets
    int size;                   // current number of elements

    // Simple hash function for string keys
    int hashFunction(const string& key) const {
        unsigned long hash = 0;
        for (char c : key) {
            hash = hash * 31 + c;  // polynomial rolling hash
        }
        return hash % capacity;
    }

    // Rehash (double capacity when load factor > 0.75)
    void rehash() {
        HashMapStringNode** oldTable = table;
        int oldCapacity = capacity;

        capacity *= 2;
        table = new HashMapStringNode*[capacity]();
        size = 0;

        for (int i = 0; i < oldCapacity; i++) {
            HashMapStringNode* current = oldTable[i];
            while (current != nullptr) {
                HashMapStringNode* next = current->next;
                insert(current->key, current->value);
                delete current;
                current = next;
            }
        }
        delete[] oldTable;
    }

public:
    HashMapString(int initialCapacity = 16) {
        capacity = initialCapacity;
        size = 0;
        table = new HashMapStringNode*[capacity]();
    }

    ~HashMapString() {
        for (int i = 0; i < capacity; i++) {
            HashMapStringNode* current = table[i];
            while (current != nullptr) {
                HashMapStringNode* toDelete = current;
                current = current->next;
                delete toDelete;
            }
        }
        delete[] table;
    }

    void insert(const string& key, File* value) {
        if ((double)size / capacity > 0.75) {
            rehash();
        }

        int index = hashFunction(key);
        HashMapStringNode* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                current->value = value; // update
                return;
            }
            current = current->next;
        }

        HashMapStringNode* newNode = new HashMapStringNode(key, value);
        newNode->next = table[index];
        table[index] = newNode;
        size++;
    }

    File* get(const string& key) const {
        int index = hashFunction(key);
        HashMapStringNode* current = table[index];

        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        return nullptr; // not found
    }

    bool remove(const string& key) {
        int index = hashFunction(key);
        HashMapStringNode* current = table[index];
        HashMapStringNode* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) {
                    table[index] = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                size--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }

};
// HEAPMAX
class MaxHeap {
private:
    vector<pair<string, long long>> heap;
    // helpers
    int parent(int i) { return (i - 1) / 2; }
    int left(int i) { return (2 * i + 1); }
    int right(int i) { return (2 * i + 2); }

    // heapify up (fix upwards after insert)
    void heapifyUp(int i) {
        while (i > 0 && heap[parent(i)].second < heap[i].second) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    // heapify down (fix downwards after delete)
    void heapifyDown(int i) {
        int largest = i;
        int l = left(i);
        int r = right(i);

        if (l<heap.size()&& heap[l].second > heap[largest].second)
            largest = l;

        if (r<heap.size() && heap[r].second > heap[largest].second)
            largest = r;

        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapifyDown(largest);
        }
    }

public:
    MaxHeap() {}

    // insert (filename, key)
    void insert(string filename, long long key) {
        heap.push_back({filename, key});
        heapifyUp(heap.size() - 1);
    }
    // get the max element
    vector<pair<string, long long>> getTopK(long long k) {
        vector<pair<string,long long >>res = heap;
   
    sort(res.begin(), res.end(), [](auto &a, auto &b) {
     return a.second > b.second;
    });
    if (k > res.size()) k = res.size();
    return vector<pair<string,long long>>(res.begin(), res.begin() + k);
}



    // get max element
    pair<string, long long> getMax() {
        if (heap.empty()) return {"", -1};
        return heap[0];
    }
    void removeByFilename(const string& filename) {
    int n = heap.size();
    for (int i = 0; i < n; i++) {
        if (heap[i].first == filename) {
            if (i == n - 1) {
                // If it's the last element, simply pop_back and return
                heap.pop_back();
                return;
            }
            // Otherwise, swap with last and pop
            swap(heap[i], heap[n - 1]);
            heap.pop_back();

            // Heapify from swapped position i
            heapifyUp(i);
            heapifyDown(i);
            return;  // exit after removing
        }
    }
}



    // remove max element
    void removeMax() {
        if (heap.empty()) return;
        heap[0] = heap.back();   // Move last element to root
        heap.pop_back();         // Remove last element
        if (!heap.empty()) heapifyDown(0); // Heapify down (if heap not empty)

    }

    // check empty
    bool isEmpty() {
        return heap.empty();
    }

    // return current size
    int getSize() {
        return heap.size();
    }

    // print heap (for debugging)
    void printHeap() {
        for (int i = 0; i < heap.size(); i++) {
            cout << "(" << heap[i].first << ", " << heap[i].second << ") ";
        }
        cout << endl;
    }
};

class FileSystem {
private:
    HashMapString files;
    MaxHeap recentFiles;   // track by last_modified
    MaxHeap biggestTrees;  // track by total_versions

public:
    FileSystem() : files(16), recentFiles(), biggestTrees() {}

    // CREATE
    void createFile(string filename) {
        if (files.get(filename) != nullptr) {
            cout << "File already exists!\n";
            return;
        }
        File* f = new File(filename);
        files.insert(filename, f);
        recentFiles.removeByFilename(filename);
        recentFiles.insert(filename, (long long)f->last_modified);
        biggestTrees.removeByFilename(filename);
        biggestTrees.insert(filename, f->total_versions);

    }

    // READ
    void readFile(string filename) {
        File* f = (File*) files.get(filename);
        if (!f) { cout << "File not found!\n"; return; }
        cout << f->active_version->content << "\n";
    }

    // INSERT
    void insertContent(string filename, string content) {
        File* f = (File*) files.get(filename);
        if (!f) { cout << "File not found!\n"; return; }

        if (f->active_version->snapshot_timestamp != 0) {
            // snapshot → create new version
            TreeNode* newNode = new TreeNode(f->total_versions, f->active_version->content + content);
            newNode->parent = f->active_version;
            f->active_version->children.push_back(newNode);
            f->active_version = newNode;
            f->version_map.insert(newNode->version_id, newNode);
            f->total_versions++;
        } else {
            // non-snapshot → edit in place
            f->active_version->content += content;
        }
        f->last_modified = time(nullptr);
        recentFiles.removeByFilename(filename);
        recentFiles.insert(filename, (long long)f->last_modified);
        biggestTrees.removeByFilename(filename);
        biggestTrees.insert(filename, f->total_versions);
    }

    // UPDATE
    void updateContent(string filename, string content) {
        File* f = (File*) files.get(filename);
        if (!f) { cout << "File not found!\n"; return; }

        if (f->active_version->snapshot_timestamp != 0) {
            TreeNode* newNode = new TreeNode(f->total_versions, content);
            newNode->parent = f->active_version;
            f->active_version->children.push_back(newNode);
            f->active_version = newNode;
            f->version_map.insert(newNode->version_id, newNode);
            f->total_versions++;
        } else {
            f->active_version->content = content;
        }
        f->last_modified = time(nullptr);
        recentFiles.removeByFilename(filename);
        recentFiles.insert(filename, (long long)f->last_modified);
        biggestTrees.removeByFilename(filename);
        biggestTrees.insert(filename, f->total_versions);
    }

    // SNAPSHOT
    void snapshotFile(string filename, string message) {
        File* f = (File*) files.get(filename);
        if (!f) { cout << "File not found!\n"; return; }
        f->active_version->snapshot_timestamp = time(nullptr);
        f->active_version->message = message;
        f->last_modified = time(nullptr);
        
        
    }

    // ROLLBACK
    void rollback(string filename, int versionID = -1) {
        File* f = (File*) files.get(filename);
        if (!f) { cout << "File not found!\n"; return; }

        if (versionID == -1) {
            if (f->active_version->parent) {
                f->active_version = f->active_version->parent;
            }
        } else {
            TreeNode* node = (TreeNode*) f->version_map.get(versionID);
            if (node) f->active_version = node;
            else cout << "Invalid version ID!\n";
        }
        f->last_modified = time(nullptr);
        recentFiles.removeByFilename(filename);
        recentFiles.insert(filename, (long long)f->last_modified);

        biggestTrees.removeByFilename(filename);
        biggestTrees.insert(filename, f->total_versions);

    }

    // HISTORY - print snapshots from root to active in chronological order
    void history(string filename) {
        File* f = (File*) files.get(filename);
        if (!f) { 
            cout << "File not found!\n"; 
            return; 
        }

        vector<TreeNode*> snapshots;
        TreeNode* curr = f->active_version;

        // Collect snapshots from active to root
        while (curr) {
            if (curr->snapshot_timestamp != 0) {
                snapshots.push_back(curr);
            }
            curr = curr->parent;
        }

        // Reverse to get root → active order
        reverse(snapshots.begin(), snapshots.end());

        // Print snapshots in chronological order
        for (TreeNode* node : snapshots) {
            cout << node->version_id << " | " 
                << ctime(&node->snapshot_timestamp)
                << " | " << node->message << "\n";
        }
    }

    

    // RECENT FILES
    void listRecent(int num) {
        MaxHeap temp = recentFiles;  // use copy constructor (shallow copy is fine)
        int count = 0;
        while (!temp.isEmpty() && count < num) {
            auto p = temp.getMax();   // p.first = filename, p.second = last_modified
            cout << p.first << " (last modified: " << p.second << ")\n";
            temp.removeMax();
            count++;
        }
    }

// BIGGEST TREES
    void listBiggest(int num) {
        MaxHeap temp = biggestTrees;
        int count = 0;
        while (!temp.isEmpty() && count < num) {
            auto p = temp.getMax();   // p.first = filename, p.second = total_versions
            cout << p.first << " (" << p.second << " versions)\n";
            temp.removeMax();
            count++;
        }
    }

};



int main() {
    FileSystem fs;

    string line;
    while (getline(cin, line)) {        
        if (line.empty()) continue;     

        stringstream ss(line);
        string cmd;
        ss >> cmd;                    // first word is command
    cmd.erase(cmd.find_last_not_of(" \r\n") + 1); // Trim trailing whitespace and carriage returns
    
        if (cmd == "CREATE") {
            string filename;
            ss >> filename;
            fs.createFile(filename);
        }
        else if (cmd == "READ") {
            string filename;
            ss >> filename;
            fs.readFile(filename);
        }
        else if (cmd == "INSERT") {
            string filename, content;
            ss >> filename;
            getline(ss, content);       // rest of line as content
            if (!content.empty() && content[0] == ' ') content.erase(0, 1);
            fs.insertContent(filename, content);
        }
        else if (cmd == "UPDATE") {
            string filename, content;
            ss >> filename;
            getline(ss, content);
            if (!content.empty() && content[0] == ' ') content.erase(0, 1);
            fs.updateContent(filename, content);
        }
        else if (cmd == "SNAPSHOT") {
            string filename, message;
            ss >> filename;
            getline(ss, message);
            if (!message.empty() && message[0] == ' ') message.erase(0, 1);
            fs.snapshotFile(filename, message);
        }
        else if (cmd == "ROLLBACK") {
            string filename;
            ss >> filename;
            int versionID = -1;
            if (ss >> versionID) fs.rollback(filename, versionID);
            else fs.rollback(filename);
        }
        else if (cmd == "HISTORY") {
            string filename;
            ss >> filename;
            fs.history(filename);
        }
        // Debug why cmd == "RECENT_FILES" doesn’t work while cmd== "RECENT" does

        else if (cmd == "RECENT_FILES") {
            int num;
            ss >> num;
            fs.listRecent(num);
        }
        else if (cmd == "BIGGEST_TREES") {
            int num;
            ss >> num;
            fs.listBiggest(num);
        }
        else if (cmd == "EXIT") {
            break;
        }
        else {
            cout << "Invalid command: " << cmd << "\n";
        }
    }

    return 0;
}



 
 





