class Solution {
public:
    vector<string> ret;
    vector<string> binaryTreePaths(TreeNode* root)
    {
        string path;
        dfs(root, path);
        return ret;
    }
    void dfs(TreeNode* root, string path)
    {
        if (root == nullptr)return;
        //判断一下当前结点是否是叶子结点
        if (root->left == nullptr && root->right == nullptr)
        {
            //如果是叶子结点，则将当前路径加上后就直接路径放入数组当中
            //然后返回
            path += to_string(root->val);
            ret.push_back(path);
            return;
        }
        //如果不是叶子结点，则就是正常结点，需要将路径更新一下
        //先更新路径，再去左子树更新，再去右子树==前序
        path += to_string(root->val);
        path += '-';
        path += '>';
        dfs(root->left, path);
        dfs(root->right, path);
    }
};
#include <vector>
class Solution {
public:
    /**
     * 代码中的类名、方法名、参数名已经指定，请勿修改，直接返回方法规定的值即可
     *
     *
     * @param root TreeNode类
     * @param sum int整型
     * @return bool布尔型
     */
    vector<int>nums;
    bool hasPathSum(TreeNode* root, int sum)
    {
        if (root == nullptr)return false;
        int ret = 0;
        dfs(root, ret);
        for (auto& it : nums)
        {
            cout << it << endl;
            if (it == sum)return true;
        }
        return false;
    }
    //这个参数就可以实现 回溯的恢复现场
    void dfs(TreeNode* root, int ret)
    {
        //如果为叶子结点，则将路径上的值添加到nums数组中
        if (root->left == nullptr && root->right == nullptr)
        {
            ret = ret + root->val;
            nums.push_back(ret);
            return;
        }
        ret = ret + root->val;
        if (root->left)dfs(root->left, ret);
        if (root->right)dfs(root->right, ret);
    }
};
class Solution {
public:
    TreeNode* guard = new TreeNode(0), * tail = guard;
    TreeNode* Convert(TreeNode* pRootOfTree)
    {
        //中序遍历能够遍历出正确结点
        //所以是需要在遍历到正确结点后就尾插即可
        Inorder(pRootOfTree);
        TreeNode* head = guard->right;
        if (head)head->left = nullptr;
        delete guard;
        return head;
    }
    void Inorder(TreeNode* root)
    {
        if (root == nullptr)return;
        Inorder(root->left);
        //尾插
        tail->right = root;
        root->left = tail;
        tail = tail->right;
        Inorder(root->right);
    }
};
#include <cinttypes>
class Solution {
public:
    /**
     * 代码中的类名、方法名、参数名已经指定，请勿修改，直接返回方法规定的值即可
     *
     *
     * @param pRoot TreeNode类
     * @return bool布尔型
     */
     //递归点是从左树和右树开始递归的
    bool istrue(TreeNode* leftroot, TreeNode* rightroot)
    {
        //--先判断传进来的结点是否结构相同，并且值是否相同--
        //如果传递的左树和右树都为空那么是对称
        if (leftroot == NULL && rightroot == NULL)return true;
        //如果在相同位置上，左子树的左边为空而右子树的右边不为空
        //或者左子树的右边为空而右子树的左边不为空或者它们的值不同则不对称
        //如果左树为空，右子不为空则不是对称的
        if (leftroot == NULL && rightroot || rightroot == NULL && leftroot)
            return false;
        //走到这里说明两个结点都不为空，那么就要继续判断了，判断两个结点的值是否相同
        if (leftroot->val != rightroot->val)return false;
        //如果都相同，则会往下继续递归
        bool a = istrue(leftroot->left, rightroot->right);
        bool b = istrue(leftroot->right, rightroot->left);
        return a && b;
    }
    bool isSymmetrical(TreeNode* pRoot)
    {
        //判断根节点是否为空，如果为空则一定是对称的
        if (pRoot == NULL)return true;
        //如果根结点不为空，则需要判断左右子树是否对称
        return istrue(pRoot->left, pRoot->right);
    }
};