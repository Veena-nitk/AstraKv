#ifndef KEYVALUESTORE_H
#define KEYVALUESTORE_H

#include <string>
#include <unordered_map>
#include <list>
#include <mutex>
#include <ctime>

using namespace std;

class Keyvaluestore
{
private:
    unordered_map<string, string> store;
    unordered_map<string, time_t> expiryMap;

    list<string> usageOrder;
    unordered_map<string, list<string>::iterator> lruPosition;

    size_t capacity;
    mutex mtx;

    void touch(string key);
    void evictIfFull();
    bool isExpired(string key);
    void removeKeyInternal(string key);

public:
    Keyvaluestore(size_t cap = 100);

    void set(string key, string value);
    void setWithTTL(string key, string value, int seconds);
    string get(string key);
    bool exists(string key);
    void del(string key);

    void save(string filename);
    void load(string filename);
};

#endif