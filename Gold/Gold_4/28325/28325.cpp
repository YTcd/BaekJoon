#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int bigRoomsCount;
    cin >> bigRoomsCount;

    vector<long long> smallRooms;
    smallRooms.resize(bigRoomsCount);

    vector<bool> bigRoomVec(bigRoomsCount, false);

    long long result = 0;
    for (int i = 0; i < bigRoomsCount; i++)
    {
        cin >> smallRooms[i];
        if (smallRooms[i] > 0)
            bigRoomVec[i] = true;
        result += smallRooms[i];
    }

    vector<long long> first_no;
    first_no.resize(bigRoomsCount);
    
    vector<long long> first_yes;
    first_yes.resize(bigRoomsCount);

    first_no[0] = 0;
    first_yes[0] = bigRoomVec[0] ? 0 : 1;
    first_no[1] = bigRoomVec[1] ? 0 : 1;
    first_yes[1] = first_yes[0];

    for (int i = 2; i < bigRoomsCount; i++)
    {
        first_no[i] = first_no[i-1];
        if (bigRoomVec[i] == false)
            first_no[i] = max(first_no[i-1], first_no[i-2] + 1);

        first_yes[i] = first_yes[i-1];
        if (bigRoomVec[i] == false && i + 1 != bigRoomsCount)
            first_yes[i] = max(first_yes[i-1], first_yes[i-2] + 1);
    }
    
    cout << result + max(first_no[bigRoomsCount - 1], first_yes[bigRoomsCount - 1]);

    return 0;
}