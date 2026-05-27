# include "Circle.hpp"


class List;
class Node
{
    private:
    Node* pPrev;		//Указатель на предыдущий элемент
	Node* pNext;		//Указатель на следующий элемент
	Circle m_Data;      //Встроенная окружность
    
    public:
    Node():pPrev(nullptr), pNext(nullptr){}
    Node(Node* left_p, const Circle *pc): pPrev(left_p), pNext(left_p->pNext), m_Data(*pc)
    {
        left_p->pNext->pPrev = this;
        left_p->pNext = this;
    }
    ~Node()
    {
        if (pPrev) pPrev->pNext = pNext;
        if (pNext) pNext->pPrev = pPrev;
        pPrev = pNext = nullptr;
    }
    double getRadius(){ return m_Data.getRadius();}
    bool operator<=(const Node& r_N) const;
    bool operator>=(const Node& r_N) const;
    bool operator<(const Node& r_N) const;
    friend class List;
    
    friend std::ostream& operator<<(std::ostream& out, const List& l);
    friend std::istream& operator>>(std::istream& in, List& l);
};

class List  
{
    private:
    Node Head;	// начало
	Node Tail;	// кончало
    size_t m_size; // размер

    public:

	List(): m_size(0) 
    { 
        Head.pNext = &Tail;
        Tail.pPrev = &Head;
    };
    ~List()
    {
        delete_all();
    }
    
// написать итератор как в 3-ей лабе. машинный эпсилан(определение), как работает merge.
    void push_front(const Circle& new_Circle);
    void push_back(const Circle& new_Circle);
    bool delete_search(const Circle& search_Circle);
    size_t delete_search_all(const Circle& search_Circle);
    void delete_all();

    void sort();
    Node* merge_sort(Node* left);
    Node* middle(Node* start);
    Node* last (Node* start);
    Node* merge (Node* left, Node* right);


    friend std::ostream& operator<<(std::ostream& out, const List& l);
    friend std::istream& operator>>(std::istream& in, List& l);
};


