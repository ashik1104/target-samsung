#include<iostream>
#include<string>
#include<queue>

using namespace std;

int k;

class tree_node
{
public:
    int val;
    tree_node *left;
    tree_node *right;
    
    tree_node(int val)
    {
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }

};

class tree_processor
{
public:
    string s;
    size_t idx;
    tree_processor(string s)
    {
        this->s = s;
        this->idx = 0;
    }

    tree_node* parse()
    {
        if(idx >= this->s.size() or this->s[idx] != '(') return NULL;
        idx++;
        if(this->s[idx] == ')')
        {
            idx++;
            return NULL;
        }

        int num = 0, sign = 1;
        if(this->s[idx] == '-')
        {
            sign = -1;
            idx++;
        }

        while(isdigit(this->s[idx]))
        {
            num = num * 10 + this->s[idx] - '0';
            idx++;
        }
        num = num * sign;

        tree_node *node = new tree_node(num);
        node->left = parse();
        node->right = parse();
        idx++;
        return node;
    }

    tree_node* build_tree()
    {
        return parse();
    }


    int k_level_sum(tree_node* root)
    {
        int sum = 0;
        queue<pair<tree_node*, int>> q;
        q.push({root, 0});

        while(!q.empty())
        {
            auto pr = q.front();
            q.pop();
            tree_node* node = pr.first;
            int l = pr.second;
            if(l == k) sum += node->val;
            if(l > k) break;

            if(node->left) q.push({node->left, l + 1});
            if(node->right) q.push({node->right, l + 1});
        }
        return sum;
    }

};

int main()
{
    string s;
    cin >> k;
    cin.ignore(); // To consume the newline
    getline(cin, s);

    tree_processor processor(s);
    tree_node* root = processor.build_tree();
    cout << processor.k_level_sum(root) << endl;
}