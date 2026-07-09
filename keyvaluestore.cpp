#include "Keyvaluestore.h"
#include <fstream>

Keyvaluestore::Keyvaluestore(size_t cap)
{
    capacity = cap;
}

void Keyvaluestore::touch(string key)
{
    if (lruPosition.find(key) != lruPosition.end())
    {
        usageOrder.erase(lruPosition[key]);
    }

    usageOrder.push_front(key);
    lruPosition[key] = usageOrder.begin();
}

void Keyvaluestore::evictIfFull()
{
    if (store.size() <= capacity)
    {
        return;
    }

    string oldestKey = usageOrder.back();
    removeKeyInternal(oldestKey);
}

bool Keyvaluestore::isExpired(string key)
{
    if (expiryMap.find(key) == expiryMap.end())
    {
        return false;
    }

    time_t expiry = expiryMap[key];

    if (expiry == 0)
    {
        return false;
    }

    return time(nullptr) >= expiry;
}

void Keyvaluestore::removeKeyInternal(string key)
{
    store.erase(key);
    expiryMap.erase(key);

    if (lruPosition.find(key) != lruPosition.end())
    {
        usageOrder.erase(lruPosition[key]);
        lruPosition.erase(key);
    }
}

void Keyvaluestore::set(string key, string value)
{
    lock_guard<mutex> lock(mtx);

    store[key] = value;
    expiryMap[key] = 0;

    touch(key);
    evictIfFull();
}

void Keyvaluestore::setWithTTL(string key, string value, int seconds)
{
    lock_guard<mutex> lock(mtx);

    store[key] = value;
    expiryMap[key] = time(nullptr) + seconds;

    touch(key);
    evictIfFull();
}

string Keyvaluestore::get(string key)
{
    lock_guard<mutex> lock(mtx);

    if (store.find(key) == store.end())
    {
        return "NOT FOUND";
    }

    if (isExpired(key))
    {
        removeKeyInternal(key);
        return "NOT FOUND";
    }

    touch(key);
    return store[key];
}

bool Keyvaluestore::exists(string key)
{
    lock_guard<mutex> lock(mtx);

    if (store.find(key) == store.end())
    {
        return false;
    }

    if (isExpired(key))
    {
        removeKeyInternal(key);
        return false;
    }

    return true;
}

void Keyvaluestore::del(string key)
{
    lock_guard<mutex> lock(mtx);
    removeKeyInternal(key);
}

void Keyvaluestore::save(string filename)
{
    lock_guard<mutex> lock(mtx);

    ofstream outFile(filename);
    if (!outFile)
    {
        return;
    }

    for (auto& pair : store)
    {
        string key = pair.first;

        if (isExpired(key))
        {
            continue;
        }

        time_t expiry = expiryMap[key];
        outFile << key << "|" << pair.second << "|" << expiry << "\n";
    }

    outFile.close();
}

void Keyvaluestore::load(string filename)
{
    lock_guard<mutex> lock(mtx);

    ifstream inFile(filename);
    if (!inFile)
    {
        return;
    }

    string line;

    while (getline(inFile, line))
    {
        size_t firstBar = line.find('|');
        size_t secondBar = line.find('|', firstBar + 1);

        if (firstBar == string::npos || secondBar == string::npos)
        {
            continue;
        }

        string key = line.substr(0, firstBar);
        string value = line.substr(firstBar + 1, secondBar - firstBar - 1);
        time_t expiry = stol(line.substr(secondBar + 1));

        store[key] = value;
        expiryMap[key] = expiry;

        touch(key);
        evictIfFull();
    }

    inFile.close();
}