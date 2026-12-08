#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int countOfLiquids;
    cin >> countOfLiquids;

    vector<int> acids;
    vector<int> alkalis;

    for (int i = 0; i < countOfLiquids; i++)
    {
        int liquid;
        cin >> liquid;
        if (liquid > 0)
        {
            acids.push_back(liquid);
        }
        else
        {
            alkalis.push_back(liquid);
        }
    }

    sort(acids.begin(), acids.end());
    sort(alkalis.begin(), alkalis.end(), greater<int>());

    int lowAnswer;
    int highAnswer;
    long long gap = LLONG_MAX;

    if (acids.size() >= 2)
    {
        lowAnswer = acids[0];
        highAnswer = acids[1];
        gap = (long long)acids[0] + acids[1];
    }
    if (alkalis.size() >= 2 && abs((long long)alkalis[0] + alkalis[1]) < gap)
    {
        lowAnswer = alkalis[1];
        highAnswer = alkalis[0];
        gap = abs((long long)alkalis[0] + alkalis[1]);
    }

    int j=0;
    for (int i = 0; i < acids.size(); i++)
    {
        int acid = acids[i];
        int prevGap = INT_MAX;
        if (j > 0)
            j--;
            
        for (; j < alkalis.size(); j++)
        {
            int alkali = alkalis[j];

            int newGap = abs(acid - (alkali * -1));

            if (newGap > prevGap)
                break;
            
            prevGap = newGap;

            if (newGap < gap)
            {
                lowAnswer = alkali;
                highAnswer = acid;
                gap = newGap;
            }
        }
    }

    cout << lowAnswer << " " << highAnswer;
    return 0;
}