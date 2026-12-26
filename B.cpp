#include <bits/stdc++.h>

using namespace std;

class Track {
public:
    string name;
    int duration;
    Track* next;

    Track(string name, int d, Track* next): name(name), duration(d), next(next) {}
    ~Track() = default;
};

class Playlist {
    Track* head;

    Playlist(Track* head): head(head) {}

    void add_track(Track* t) {
        if (head == nullptr) {
            head = t;
        }
        Track* cur = head;
        while (cur->next != nullptr) {
            cur = cur->next;
        }
        cur->next = t;
    }

    int total_duration() {
        int s = 0;
        for (Track* cur = head; cur != nullptr; cur = cur->next) {
            s += cur->duration;
        }
        return s;
    }

    int track_count() {
        int s = 0;
        for (Track* cur = head; cur != nullptr; cur = cur->next) {
            s++;
        }
        return s;
    }

    int count_long_tracks(int limit) {
        int s = 0;
        for (Track* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->duration > limit) {
                s++;
            }
        }
        return s;
    }

    bool is_sorted_by_duration() {
        bool flag = true;
        for (Track* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->next != nullptr && cur->duration > cur->next->duration) {
                flag = false;
                break;
            }
        }
        return flag;
    }

    ~Playlist() {
        Track* i = head;
        Track* p = nullptr;
        while (i != nullptr) {
            p = i;
            delete p;
            i = i->next;
        }
    }
};

int main() {
    int n;
    cin >> n;
}