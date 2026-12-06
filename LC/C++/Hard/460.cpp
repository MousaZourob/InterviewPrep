class LFUCache {
    struct Node {
        int key;
        int val;
        int freq;
    };

    int capacity_;
    int minFreq_;

    std::unordered_map<
        int,
        std::list<Node>
    > freqs_;
    std::unordered_map<
        int,
        std::list<Node>::iterator
    > cache_;

    void touch(std::list<Node>::iterator node) {
        int freq = node->freq;
        node->freq++;

        freqs_[freq + 1].splice(
            freqs_[freq + 1].begin(),
            freqs_[freq],
            node
        );

        if (freqs_[freq].empty()) {
            freqs_.erase(freq);

            if (freq == minFreq_) minFreq_++;
        }
    }

public:
    LFUCache(int capacity) 
        : capacity_{capacity}, minFreq_{0} {}
    
    int get(int key) {
        if (!cache_.contains(key)) {
            return -1;
        }

        auto node = cache_[key];
        int val = node->val;

        touch(node);
        return val;
    }
    
    void put(int key, int value) {
        if (cache_.contains(key)) {
            auto node = cache_[key];
            node->val = value;
            touch(node);
            return;
        }

        if (cache_.size() == capacity_) {
            auto node = freqs_[minFreq_].back();
            cache_.erase(node.key);
            freqs_[minFreq_].pop_back();

            if (freqs_[minFreq_].empty()) {
                freqs_.erase(minFreq_);
            }
        }

        freqs_[1].emplace_front(key, value, 1);
        cache_[key] = freqs_[1].begin();
        minFreq_ = 1;
    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */