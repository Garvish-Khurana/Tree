#include<bits/stdc++.h>
#include<chrono>
using namespace std;

struct Node{
    int data;
    struct Node*left;
    struct Node*right;
    Node(int val){
        data =val;
        left=NULL;
        right=NULL;
    }
};
void Preorder(Node* root){
    if(root==NULL){
        return ;
    }
    cout<<root->data<<" ";
    Preorder(root->left);
    Preorder(root->right);
}
void Inorder(Node* root, vector<int>& ans){
    if(root==NULL)return ;
    Inorder(root->left,ans);
    ans.push_back(root->data);
    Inorder(root->right,ans);
}
void Postorder(Node* root){
    if(root==NULL)return ;
    Postorder(root->left);
    Postorder(root->right);
    cout<<root->data<<" "; 
}
void Levelorder(Node* root){
//    queue<Node*> q;
//    q.push(root);
//}
//vector<vector<int>> Levelorder(Node* root){
 //   vector<vector<int>> result;
    if(root==NULL)return ;
    queue<Node*> q;
    q.push(root);
    while(!q.empty()){
        Node* node=q.front();
        cout<<q.front()->data<<" ";
        q.pop();
        if(node->left!=NULL)q.push(node->left);
        if(node->right!=NULL)q.push(node->right);
    }
}
vector<vector<int>> levelOrder(Node* root) {
    vector<vector<int>> ans;
    if(root==NULL)return ans;

    queue<Node*> nodeQueue;
    nodeQueue.push(root);
    //bool flag=true; zigzag;

    while(!nodeQueue.empty()){
        int size=nodeQueue.size();

        vector<int> row(size);
        for(int i=0;i<size;i++){
            Node* node =nodeQueue.front();
            nodeQueue.pop();
            // zigzag int index=(flag)?i : size-1-i;

            row[i]=node->data; //index ;
            if(node->left){
                nodeQueue.push(node->left);
            }
            if(node->right){
                nodeQueue.push(node->right);
            }
        }
    // flag=!flag; zizag
        ans.push_back(row);
    }
    return ans;
}
int maximun_depth(Node* root){
    if(root==NULL)return 0;

    int lh=maximun_depth(root->left);
    int rh=maximun_depth(root->right);

    return 1+max(lh,rh);
}

int height(Node* root){
    if(root==NULL)return 0;
    int lh=height(root->left);
    if(lh==-1)return -1;
    int rh=height(root->right);
    if(rh==-1)return -1;
    if(abs(lh-rh)>1)return -1;
    return 1+max(lh,rh);
}
bool isBalanced(Node* root){
    return height(root)!=-1;
}

int diameteroftre(Node* root){
    if(root==NULL)return 0;

    int lh=diameteroftre(root->left);
    int rh=diameteroftre(root->right);
    int maxi=max(lh+rh,maxi);
    return max(rh,lh)+1;
}
vector<int> inorderTraversal(Node* root) {
    vector<int> ans;
    Inorder(root,ans);
    return ans;
}
vector<vector<int>> verticalTraversal(Node* root) {
    map<int,map<int,multiset<int>>> nodes;
    queue<pair<Node*,pair<int,int>>> todo;
    todo.push({root,{0,0}});
    while(!todo.empty()){
        auto p =todo.front();
        todo.pop();
        Node* node=p.first;
        int x=p.second.first;
        int y=p.second.second;

        nodes[x][y].insert(node->data);
        if(node->left){
                todo.push({node->left,{x-1,y+1}});

        }
        if(node->right){
            todo.push({node->right,{x+1,y+1}});
        }
    }
        vector<vector<int>>ans;
        for(auto p: nodes){
            vector<int> col;
            for(auto q :p.second){
                col.insert(col.end(),q.second.begin(),q.second.end());
            }
            ans.push_back(col);
        }
    return ans;
    }
    vector<int> topView(Node *root) {//bottom
        vector<int> res;
        if(root==NULL)return res;
        map<int,int> mpp;
        queue<pair<Node*,int>> q;
        q.push({root,0});
        while(!q.empty()){
            auto it=q.front();
            q.pop();
            Node* node=it.first;
            int line=it.second;

            if(mpp.find(line)==mpp.end()){
                mpp[line]=node->data;//bottom view only write this statement ;
            }
            if(node->left!=NULL){
                q.push({node->left,line-1});
            }
            if(node->right!=NULL){
                q.push({node->right,line+1});
            }
        }
            for(auto it:mpp){
                res.push_back(it.second);
            }
            return res;
    }
    void travel(Node* root, int level,vector<int> &ans){
        if(root==NULL)return ;

        if(ans.size()==level){
            ans.push_back(root->data);
        }
            travel(root->right,level+1,ans);//lftview right=left;
            travel(root->left,level+1,ans);//leftview left=right;
        }
    vector<int> rightView(Node *root)//left
    {
       vector<int>ans;
       travel(root,0,ans);
       return ans;
    }
int main(){
    struct Node*root;
    root = new Node(3);
    root->left = new Node(9);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->left->right->right = new Node(4);
    root->left->right->right->right = new Node(4);
    // vector<vector<int>> ans=levelOrder(root);
    // for(int i=0;i<ans.size();i++ ){
        // for(int j=0;j<ans[i].size();j++){
            // cout<<ans[i][j]<<" ";
        // }
    // }
    vector<int> ans=rightView(root);
    for(int i=0;i<ans.size();i++){
            cout<<ans[i]<<" ";
    }
    return 0;
}
