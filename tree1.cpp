#include<bits/stdc++.h>
#include<chrono>
using namespace std;
struct ListNode{
	int val;
	ListNode* next;

	ListNode(int data){
		val=data;
		next=nullptr;
	}
};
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
ListNode* convertll(vector<int> &arr){
	if(arr.size()==0)return nullptr;
    ListNode* head =new ListNode(arr[0]);
    ListNode* mover=head;
    for(int i=1;i<arr.size();i++){
        ListNode* temp=new ListNode(arr[i]);
        mover->next=temp;
        mover=temp;
    }
    return head;

} 
ListNode* swap2(ListNode* head){
	if(head==NULL || head->next==NULL){return head;}
	ListNode* t1=head->next;
	ListNode* temp =head->next;
	t1=t1->next;
	temp->next= head;
	head->next=(swap2(t1));
	return temp;
}

ListNode* dele(ListNode* head) {
	ListNode* t1=head;
	ListNode* dummynode=new ListNode(-1);
	ListNode* pre=t1;
	ListNode* curr=dummynode;
	while(t1!=NULL && t1->next!=NULL){
			if(t1->next->val==pre->val){
			t1=t1->next;
		}
		else{curr->next=pre;
			pre=t1->next;
			t1=t1->next;
			curr=curr->next;
			
		}
	}
	return dummynode->next;
}
bool isleaf(Node* root){
    if(root->left==NULL&& root->right==NULL)
	return true;
    else false;
}
void addleaves(Node* root,vector<int> &rev){
    if(isleaf(root)){
        rev.push_back(root->data);
        return ;
    }
    if(root->left)addleaves(root->left,rev);
    if(root->right)addleaves(root->right,rev);
}

void addright(Node* root,vector<int> &rev){
    Node* curr=root->right;
    vector<int> temp;
    while(curr){
        if(!isleaf(curr))temp.push_back(curr->data);
        if(curr->right)curr=curr->right;
        else curr=curr->left;
    }
    for(int i=temp.size()-1;i>=0;--i){
        rev.push_back(temp[i]);
    }
}

void addleft(Node* root,vector<int> &rev){
    Node* curr=root->left;
    while(curr){
        if(!isleaf(curr))rev.push_back(curr->data);
        if(curr->left)curr=curr->left;
        else curr=curr->right;
    }
}

vector<int> boundaryTraversal(Node *root) {
	vector<int> rev;
	if(root==NULL)return rev;
	if(!isleaf(root))rev.push_back(root->data);
	
	addleft(root,rev);
	addleaves(root,rev);
	addright(root,rev);
	return rev;
}
int main(){
	struct Node*root;
	root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->left->right->left = new Node(8);
    root->left->right->right = new Node(9);
	root->right->left= new Node(6);
	root->right->right-new Node(7);

vector<int> ans=boundaryTraversal(root);
for(int i=0;i<ans.size();i++){
	cout<<ans[i];
}
	return 0;
}