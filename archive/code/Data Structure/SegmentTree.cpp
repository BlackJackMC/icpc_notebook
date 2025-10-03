#include <bits/stdc++.h>

using namespace std;

template <
    typename T,
    typename U>
class segment_tree
{
private:
    struct node
    {
        T value;
        U cache;
        node *left, *right;
        node() : value(T()), cache(U()), left(nullptr), right(nullptr) {}
        void clear_cache()
        {
            this->cache = U();
        }
        void add_left()
        {
            if (left != nullptr)
                return;
            left = new node();
        }
        void add_right()
        {
            if (right != nullptr)
                return;
            right = new node();
        }
    };

    int index = 1;
    int __sz = 0;
    T INVALID;
    function<T(T, T)> combine;
    function<T(T, U, int)> apply;
    function<U(U, U)> compose;

    node *head;

    void sync(node *curr, int l, int r, U new_value)
    {
        curr->value = apply(curr->value, new_value, r - l + 1);
        curr->cache = compose(curr->cache, new_value);
    }

    void push(node *curr, int l, int r)
    {
        int mid = (l + r) >> 1;

        curr->add_left();
        curr->add_right();

        sync(curr->left, l, mid, curr->cache);
        sync(curr->right, mid + 1, r, curr->cache);

        curr->clear_cache();
    }

    T get(int u, int v, int l, int r, node *curr)
    {
        if (u <= l and r <= v)
            return curr->value;
        if (r < u or l > v)
            return INVALID;
        push(curr, l, r);
        int mid = (l + r) >> 1;
        T result = INVALID;
        result = combine(result, get(u, v, l, mid, curr->left));
        result = combine(result, get(u, v, mid + 1, r, curr->right));

        return result;
    }

    void update(U new_value, int u, int v, int l, int r, node *curr)
    {
        if (r < u or l > v)
            return;
        if (u <= l and r <= v)
        {
            sync(curr, l, r, new_value);
            return;
        }
        int mid = (l + r) >> 1;
        T left_val, right_val;
        push(curr, l, r);

        update(new_value, u, v, l, mid, curr->left);
        update(new_value, u, v, mid + 1, r, curr->right);
        curr->value = combine(curr->left ? curr->left->value : INVALID,
                              curr->right ? curr->right->value : INVALID);
        return;
    }

public:
    segment_tree(T invalid,
                 function<T(T, T)> combine,
                 function<T(T, U, int)> apply,
                 function<U(U, U)> compose,
                 int index = 1)
    {
        this->INVALID = invalid;
        this->combine = combine;
        this->apply = apply;
        this->compose = compose;
        head = new node();
    }

    void resize(const size_t size, int index = 1)
    {
        this->index = index;
        this->__sz = size;
    }

    T get(int l, int r)
    {
        return get(l, r, this->index, this->size() - this->index, this->head);
    }

    void update(int l, int r, U value)
    {
        update(value, l, r, this->index, this->size() - this->index, this->head);
    }

    size_t size() const
    {
        return this->__sz;
    }
};