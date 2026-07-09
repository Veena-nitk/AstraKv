#include <iostream>
#include <sstream>

#include "Keyvaluestore.h"

using namespace std;

int main()
{
    Keyvaluestore kv(100);

    cout << "AstraKV v2.0 (persistence + LRU + TTL + thread safety)" << endl;

    while (true)
    {
        cout << "> ";

        string input;
        getline(cin, input);

        if (input.empty())
        {
            continue;
        }

        stringstream ss(input);

        string command;
        ss >> command;

        if (command == "SET")
        {
            string key;
            string value;
            string maybeTTL;
            string seconds;

            ss >> key >> value;

            if (key.empty() || value.empty())
            {
                cout << "Invalid SET command" << endl;
                continue;
            }

            ss >> maybeTTL;

            if (maybeTTL == "TTL")
            {
                ss >> seconds;

                if (seconds.empty())
                {
                    cout << "Invalid TTL value" << endl;
                    continue;
                }

                kv.setWithTTL(key, value, stoi(seconds));
            }
            else
            {
                kv.set(key, value);
            }

            cout << "OK" << endl;
        }

        else if (command == "GET")
        {
            string key;
            ss >> key;

            if (key.empty())
            {
                cout << "Invalid GET command" << endl;
                continue;
            }

            cout << kv.get(key) << endl;
        }

        else if (command == "DELETE")
        {
            string key;
            ss >> key;

            if (key.empty())
            {
                cout << "Invalid DELETE command" << endl;
                continue;
            }

            kv.del(key);

            cout << "OK" << endl;
        }

        else if (command == "EXISTS")
        {
            string key;
            ss >> key;

            if (key.empty())
            {
                cout << "Invalid EXISTS command" << endl;
                continue;
            }

            if (kv.exists(key))
            {
                cout << "TRUE" << endl;
            }
            else
            {
                cout << "FALSE" << endl;
            }
        }

        else if (command == "SAVE")
        {
            kv.save("storage/data.db");
            cout << "Saved to disk" << endl;
        }

        else if (command == "LOAD")
        {
            kv.load("storage/data.db");
            cout << "Loaded from disk" << endl;
        }

        else if (command == "EXIT")
        {
            cout << "Goodbye!" << endl;
            break;
        }

        else
        {
            cout << "Unknown command" << endl;
        }
    }

    return 0;
}