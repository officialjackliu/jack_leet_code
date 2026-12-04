class TimeMap {
private:
    unordered_map<string, vector<pair<int, string>>> time_map; // <key, <timestamp, value>>
public:
    TimeMap() {
        // time_map;
    }
    // All the timestamps timestamp of set are strictly increasing.
    void set(string key, string value, int timestamp) {
        time_map[key].push_back({timestamp, value});
    }
    
    string get(string key, int timestamp) {
        // base case key does not exist
        if (time_map.count(key) == 0) {
            return "";
        }
        // parameter timestamp is not a key in time_map, find it using binary search 
        vector<pair<int, string>>& time_val_set = time_map[key];
        // base case: timestamp smaller than every value
        if (time_val_set[0].first > timestamp) {
            return "";
        }
        int right_index = time_val_set.size() - 1;
    
        int left_index = 0;
        int best_index = -1;
        while (left_index <= right_index) {
            int middle_index = (right_index + left_index) / 2;
            // cout << "   middle index is " << middle_index << endl:
            int time = time_val_set[middle_index].first;
            // equal return stop; smaller search in upper half; greater search in lower half
            if (time == timestamp) {
                return time_val_set[middle_index].second;
            }
            else if (time < timestamp) {
                best_index = middle_index;
                left_index = middle_index + 1;
            }
            else {
                right_index = middle_index - 1;
            }
        }
        return (best_index == -1) ? "" : time_val_set[best_index].second;

        // if (time_vals.count(timestamp) == 0) {
        //     for (auto it = time_vals.rbegin(); it != time_vals.rend(); it++) {
        //         if (it->first <= timestamp) {
        //             return time_vals[it->first];
        //         }
        //     }
        //     return "";
        // } else {
        //     return time_vals[timestamp];
        // }
    }
};

/**
 * Your TimeMap object will be instantiated and called as such:
 * TimeMap* obj = new TimeMap();
 * obj->set(key,value,timestamp);
 * string param_2 = obj->get(key,timestamp);
 */