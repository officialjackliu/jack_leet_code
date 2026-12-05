class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        int meeting_rooms = 1; 
        // two pointer, point to extreme earilest start, latest end any meeting in that pointer range needs an additional meeting room
        
        // sort by start time 
        // the start time restricts the start time in ascending, allow us ot assume start time always happen after
        sort(intervals.begin(), intervals.end(), [](vector<int>& a, vector<int>& b){
            return a[0] < b[0];
        });
        priority_queue<int, vector<int>, greater<int>> earilest_end;
        // initial start
        earilest_end.push(intervals[0][1]);

        for (int i = 1; i < intervals.size(); i++) {
            int start_time = intervals[i][0];
            // need to add a meeting room 
            if (start_time < earilest_end.top()) {
                meeting_rooms++; 
            }
            // write replacement logic, when to pop 
            else if (start_time >= earilest_end.top()) {
                earilest_end.pop();
            }
            earilest_end.push(intervals[i][1]);
        }

        return meeting_rooms;
    }
};