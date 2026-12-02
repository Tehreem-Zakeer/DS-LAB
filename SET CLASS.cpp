#include <iostream>
template <typename T>
struct node
{
	T val;
	node<T>* parent, * left, * right;
};
template <typename T>
class set
{
private:
	node <T>* H;
	int n;
public:
	//constructor
	set()
	{
		H = new node <T>;
		H->parent = H->left = H->right = H;
		n = 0;
	}

	//insert
	void insert(const T& val)
	{
		node <T>* temp;
		temp = new node <T>;
		temp->val = val;
		temp->parent = temp->left = temp->right = H;

		if (H->parent == H)
		{
			H->parent = H->left = H->right = temp;
			++n;
			return;
		}

		node <T>* ptr;
		ptr = H->parent;

		while (1)
		{
			if (val < ptr->val)
			{
				if (ptr->left != H)
				{
					ptr = ptr->left;
				}
				else
				{
					ptr->left = temp;
					temp->parent = ptr;
					if (val < H->left->val)
					{
						H->left = temp;
					}
					++n;
					break;
				}
			}
			else if (ptr->val < val)
			{
				if (ptr->right != H)
				{
					ptr = ptr->right;
				}
				else
				{
					ptr->right = temp;
					temp->parent = ptr;
					if (H->right->val < val)
					{
						H->right = temp;
					}
					++n;
					break;
				}
			}
			else
			{
				delete temp;
				return;
			}
		}
	}


	class iterator
	{
	private:
		node <T>* ptr;
		friend class set;
	public:
		//* operator
		const T& operator * ()const
		{
			return this->ptr->val;
		}
	};

	class reverse_iterator
	{
	private:
		node <T>* ptr;
		friend class set;
	public:
		//* operator
		const T& operator * ()const
		{
			return this->ptr->val;
		}
	};

	//find
	iterator find(const T& val)const
	{
		iterator it;
		node<T>* ptr;
		ptr = H->parent;
		while (ptr != H)
		{
			if (val == ptr->val)
			{
				it.ptr = ptr;
				return it;
			}
			else if (val < ptr->val)
			{
				ptr = ptr->left;
			}
			else
			{
				ptr = ptr->right;
			}
		}
		it.ptr = H;
		return it;
	}


	//begin
	iterator begin()
	{
		iterator it;
		it.ptr = H->left;
		return it;
	}
	//end
	iterator end()
	{
		iterator it;
		it.ptr = H;
		return it;
	}

	//rbegin
	reverse_iterator r_begin()
	{
		reverse_iterator it;
		it.ptr = H->right;
		return it;
	}
	//rend
	reverse_iterator r_end()
	{
		reverse_iterator it;
		it.ptr = H;
		return it;
	}

	//empty
	bool empty()const
	{
		return n == 0;
	}
	//size
	int size()const
	{
		return n;
	}
	//erase
	void erase(iterator pos)
	{
		node <T>* ptr = pos.ptr;
		if (ptr->left == H && ptr->right == H)      // leaf node
		{
			node <T>* par = ptr->parent;
			if (par == H)
			{
				H->parent = H->left = H->right = H;
			}
			else
			{
				if (par->left == ptr)
					par->left = H;
				else
					par->right = H;
				if (ptr == H->left)
					H->left = par;
				if (ptr == H->right)
					H->right = par;
			}
			delete ptr;
			--n;
		}
		else if (ptr->left != H && ptr->right == H)  // only left child
		{
			node <T>* child = ptr->left;
			child->parent = ptr->parent;
			if (ptr->parent == H)
				H->parent = child;
			else if (ptr->parent->left == ptr)
				ptr->parent->left = child;
			else
				ptr->parent->right = child;
			if (ptr == H->right)
			{
				node <T>* m = child;
				while (m->right != H)
					m = m->right;
				H->right = m;
			}
			delete ptr;
			--n;
		}
		else if (ptr->left == H && ptr->right != H)     // only right child
		{
			node <T>* child = ptr->right;
			child->parent = ptr->parent;
			if (ptr->parent == H)
				H->parent = child;
			else if (ptr->parent->left == ptr)
				ptr->parent->left = child;
			else
				ptr->parent->right = child;
			if (ptr == H->left)
			{
				node <T>* min_node = child;
				while (min_node->left != H)
					min_node = min_node->left;
				H->left = min_node;
			}
			delete ptr;
			--n;
		}
	}

};

int main()
{
	set<int> t;
	t.insert(5);
	t.insert(10);
	t.insert(15);
	t.insert(20);
	t.insert(30);
	t.insert(35);
	t.insert(40);
	t.insert(50);
	t.insert(60);
	t.insert(70);
	t.insert(80);
	t.insert(85);
	t.insert(90);


	
}