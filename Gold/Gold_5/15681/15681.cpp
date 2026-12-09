#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

struct NodeInfo {
    vector<int> links;
    int subtreeSize = 1;
};

vector<NodeInfo> nodes;

int DFS(NodeInfo& node, int current, int parent)
{
    int childCount  = node.links.size();

    for (int i = 0; i < childCount; i++)
    {
        int linkIndex = node.links[i];
        if (linkIndex == parent)
            continue;
        int childSubtreeSize = DFS(nodes[linkIndex-1], linkIndex, current);
        node.subtreeSize += childSubtreeSize;
    }

    return node.subtreeSize;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int nodeCount, numOfRoot, queryCount;
    cin >> nodeCount >> numOfRoot >> queryCount;
    
    nodes.resize(nodeCount);

    for (int i = 0; i < nodeCount -1 ; i++)
    {
        int linkF, linkB;
        cin >> linkF >> linkB;

        nodes[linkF-1].links.push_back(linkB);
        nodes[linkB-1].links.push_back(linkF);
    }

    DFS(nodes[numOfRoot - 1], numOfRoot, -1);

    for (int j = 0; j < queryCount; j++)
    {
        int query;
        cin >> query;
        cout << nodes[query-1].subtreeSize << "\n";
    }

   return 0;
}