# include "Node_List.hpp"
#include <cstddef>

bool Node::operator<=(const Node& r_N) const
{
    if (m_Data <= r_N.m_Data)
    {
        return true;
    }
    return false;
}

bool Node::operator>=(const Node& r_N) const
{
    if (m_Data >= r_N.m_Data)
    {
        return true;
    }
    return false;
}

bool Node::operator<(const Node& r_N) const
{
    if (m_Data < r_N.m_Data)
    {
        return true;
    }
    return false;
}


void List::push_back(const Circle& new_Circle)
{
    new Node(Tail.pPrev, &new_Circle);
    m_size++;
}

void List::push_front(const Circle& new_Circle)
{
    new Node(&Head, &new_Circle);
    m_size++;
} 

bool List::delete_search(Circle const& search_Circle)
{
    if (m_size == 0)
    {
        return false;
    }
    Node* search = Head.pNext;
    while (search != &Tail) 
    {
        Node* next = search->pNext;
        if (search->m_Data == search_Circle)
        {
            delete search;
            m_size--;
            return true;
        }
        search=next;
    }
    return false;
}

size_t List::delete_search_all(Circle const& search_Circle)
{
    if (m_size == 0)
    {
        return false;
    }
    size_t old_size = m_size;
    Node* search = Head.pNext;
    while (search != &Tail) 
    {
        Node* next = search->pNext;
        if (search->m_Data == search_Circle)
        {
            delete search;
            m_size--;
        }
        search=next;
    }
    return old_size-m_size;

}


void List::delete_all()
{
    if (m_size == 0)
    {
        return;
    }
    Node* search = Head.pNext;
    while (search != &Tail) 
    {
        Node* next = search->pNext;
        delete search;
        search=next;
    }
    m_size=0;
}






Node* List::last (Node* start)
{
    Node* i = start;
    while (i->pNext!= nullptr)
    {
        i = i->pNext;
    }
    return i;
}

void List::sort()
{
    if (m_size == 0 || m_size == 1)
    {
        return;
    }
    if (m_size == 2)
    {
        Node* first = Head.pNext;
        Node* second = first->pNext;

        if (*first <= *second)
        {
            return;
        }
        else
        {
            Head.pNext = second;
            second->pPrev = &Head;

            second->pNext = first;
            first->pPrev = second;

            first->pNext = &Tail;
            Tail.pPrev = first;

            return;
        }
    }
    Node* first = Head.pNext;
    Node* last_node = Tail.pPrev;

    first->pPrev = nullptr;
    last_node->pNext = nullptr;

    Node* new_head = merge_sort(first);

    Node* new_last = last(new_head);

    Head.pNext = new_head;
    new_head->pPrev = &Head;

    new_last->pNext = &Tail;
    Tail.pPrev = new_last;
}
//                     3 4 31 1 5
//                  3 4          31 1 5 (1 5 31)
//                 (3 4)       31 3      1 5
//                            (3 31)    (1 5)
// (3 31)  (5)
// (31) (5)

Node* List::merge(Node* left, Node* right)
{
    if (left==nullptr) return right;
    if (right==nullptr) return left;

    if (*left <= *right)
    {
        left->pNext = merge(left->pNext, right);
        if (left->pNext)
            left->pNext->pPrev = left;
        left->pPrev= nullptr;
        return left;    
    }
    else
    {
        right->pNext = merge(left, right->pNext);
        if (right->pNext)
            right->pNext->pPrev = right;
        right->pPrev= nullptr;
        return right;    
    }
}


Node* List::merge_sort(Node* left)
{
    if (left->pNext == nullptr)
    {
        return left;
    }
    Node* next_l = middle(left);

    next_l->pPrev->pNext = nullptr;
    next_l->pPrev = nullptr;

    Node* new_left = merge_sort(left);
    Node* new_right = merge_sort(next_l);

    return merge(new_left, new_right);
}

Node* List::middle(Node* start)
{
    Node* car_1 = start;
    Node* car_2 = start->pNext;

    while (true)
    {
        if (car_2->pNext == nullptr)
        {
            return car_1->pNext;
        }
        if (car_2->pNext->pNext == nullptr)
        {
            return car_1->pNext->pNext;
        }
        car_1 = car_1->pNext;
        car_2 = car_2->pNext->pNext;
    }
}


std::ostream& operator<<(std::ostream& out, const List& l)
{
    const Node* cur = l.Head.pNext;

    out << "Размер листа: " << l.m_size << std::endl;

    if (cur == &l.Tail)
    {
        out << "Список пуст" << std::endl;
        return out;
    }

    while (cur != &l.Tail)
    {
        out << "r = " << cur->m_Data.radius;
        out << ", x = " << cur->m_Data.center.x;
        out << ", y = " << cur->m_Data.center.y << std::endl;

        cur = cur->pNext;
    }

    return out;
}


std::istream& operator>>(std::istream& in, List& l)

{
    l.delete_all();

    char w1[20], w2[20];
    size_t count = 0;

    in >> w1 >> w2 >> count;
    if (!in) return in;

    for (size_t i = 0; i < count; i++)
    {
        char tag_r, tag_x, tag_y;
        char eq1, eq2, eq3;
        double r, x, y;
        char sign_r, sign_x;

        in >> tag_r >> eq1 >> r >> sign_r
           >> tag_x >> eq2 >> x >> sign_x
           >> tag_y >> eq3 >> y;

        if (!in) return in;

        l.push_back(Circle(r, x, y));
    }

    return in;
}
