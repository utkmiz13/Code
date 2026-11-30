
#include <bits/stdc++.h>
using namespace std;

class Twitter {
public:
    int timestamp = 0;

    // userId -> list of tweets (time, tweetId)
    unordered_map<int, vector<pair<int, int>>> tweets;

    // followerId -> set of followees
    unordered_map<int, unordered_set<int>> following;

    Twitter() {
        
    }

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({timestamp++, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        priority_queue<tuple<int, int, int>> pq;

        // Include user's own tweets
        if (!tweets[userId].empty()) {
            int idx = tweets[userId].size() - 1;
            pq.push({tweets[userId][idx].first, userId, idx});
        }

        // Include followed users' latest tweets
        for (int followee : following[userId]) {
            if (!tweets[followee].empty()) {
                int idx = tweets[followee].size() - 1;
                pq.push({tweets[followee][idx].first, followee, idx});
            }
        }

        vector<int> feed;

        while (!pq.empty() && feed.size() < 10) {
            auto [time, uid, idx] = pq.top();
            pq.pop();

            feed.push_back(tweets[uid][idx].second);

            // Add the previous tweet from the same user
            if (idx > 0) {
                pq.push({
                    tweets[uid][idx - 1].first,
                    uid,
                    idx - 1
                });
            }
        }

        return feed;
    }

    void follow(int followerId, int followeeId) {
        following[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};
