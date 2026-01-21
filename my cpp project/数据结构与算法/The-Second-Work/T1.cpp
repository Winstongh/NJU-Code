//
// Created by chenwang on 24-11-15.
//
#include<bits/stdc++.h>
using namespace std;

struct TreeNode {
    string val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(string x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(string x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


    vector<vector<string>> zigzagLevelOrder(TreeNode* root) {
        //构建一棵树
        vector<string> values;
        string value;
        while(cin>>value){
            if(value=="end")break;
            values. push_back (value);
        }
        queue<TreeNode *> tree;
        if(values[0]!="null"){
            root=new TreeNode(values[0]);
            tree. push (root);
        }else{
            root=nullptr;
        }
        for(int i=1;i<values.size();i+=2){
            TreeNode* node=tree.front();
            if(values[i]!="null"){
                node->left=new TreeNode(values[i]);
                tree. push (node->left);
            }else{
                node->left= nullptr;
            }

            if(i+1<values.size()){
                if(values[i+1]!="null"){
                    node->right=new TreeNode(values[i+1]);
                    tree.push(node->right);
                }else{
                    node->right=nullptr;
                }
            }
            tree.pop();
        }

        vector<vector<string>> res;
        if(root==nullptr)return res;

        TreeNode* node=root;
        deque<TreeNode *> q;
        q.push_back(node);

        bool leftToRight=true;

        while (!q.empty()) {
            int width = q.size();
            vector<string> curlevel;
            for (int i = 0; i < width; ++i) {
                TreeNode* node;
                if (leftToRight) {
                    node = q.front();
                    q.pop_front();
                    curlevel.push_back(node->val);
                    if (node->left) q.push_back(node->left);
                    if (node->right) q.push_back(node->right);
                } else {
                    node = q.back();
                    q.pop_back();
                    curlevel.push_back(node->val);
                    if (node->right) q.push_front(node->right);
                    if (node->left) q.push_front(node->left);
                }
            }
            res.push_back(curlevel);
            leftToRight = !leftToRight;
        }
        return res;
    }


int main(){

    TreeNode* treenode;
    vector<vector<string>> res;
    res=zigzagLevelOrder(treenode);
    for (const auto& level : res) {
        for (const auto& val : level) {
            cout << val << " ";
        }
        cout << endl;
    }
    return 0;
}
