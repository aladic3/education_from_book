//
// Created by Dmytrenko Kyrylo on 06.10.2026.
//
module;
#include <algorithm>

export module chapter19.list;


export namespace ch19::list {
template<typename T>
struct Link {
  Link(T&& el = T{}, Link* prev = nullptr, Link* next = nullptr) : _prev(prev),
  _next(next), _element(std::move(el)){}

  [[nodiscard]] static Link* bad_insert_static(Link* prev, T&& el);
  [[nodiscard]] static Link* bad_insert_static(Link* prev, const T& el);

  [[nodiscard]] static Link* good_insert_static(Link* prev, T&& el);
  [[nodiscard]] static Link* good_insert_static(Link* prev, const T& el);

  void set_next(Link* next){_next = next;}
  void set_prev(Link* prev){_prev = prev;}

  Link* erase();
  T& get_value(){return _element;}
  const T& get_value() const {return _element;}

  T& element(){return _element;}
  Link* prev() {return _prev;}
  Link* next() {return _next;}

private:
  Link* bad_insert(Link* prev);
  Link* good_insert(Link* prev);



  Link* _prev ;
  Link* _next ;
  T _element;
};






template<typename T>
struct List {

  struct iterator;

  List();
  List(std::initializer_list<T> lst);
  ~List();

  void pop_back();
  void pop_front();

  T& front();
  T& back();

  iterator erase(iterator);

  iterator push_back(T&&);
  iterator push_back(const T&);

  iterator push_front(T&&);
  iterator push_front(const T&);

  iterator insert(T&&, iterator prev);
  iterator insert(const T&, iterator prev);


  iterator begin(); // begin != first
  //iterator end();

  iterator begin() const;
  iterator end() const;

private:

  Link<T>* first; // first and last are empty. for front/back
  Link<T>* last;
};

/// this list as how one linked list implementation (in my opinion)
template<typename T>
struct List_v2 {
  using iterator = List<T>::iterator;
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using reference = T&;
  using pointer = T*;
  using iterator_category = std::forward_iterator_tag;


  List_v2();
  List_v2(std::initializer_list<value_type> lst);
  ~List_v2();

  void pop_back();
  void pop_front();

  reference front();
  reference back();
  reference front() const;
  iterator back() const;

  iterator erase(iterator);

  iterator push_back(T&&);
  iterator push_back(const T&);

  iterator push_front(T&&);
  iterator push_front(const T&);

  iterator insert(T&&, iterator prev);
  iterator insert(const T&, iterator prev);


  iterator begin();
  //iterator end();

  iterator begin() const;
  iterator end() const;

private:
  Link<value_type>* first;
};

template<typename T>
struct List<T>::iterator {
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using reference = T&;
  using pointer = T*;
  using iterator_category = std::forward_iterator_tag;

  iterator( Link<value_type>* el): link(el){}
  iterator() : link(nullptr){}


  bool operator==(const iterator & i) const{return i.link == link;}
  bool operator!=(const iterator & i) const {return i.link != link;}

  reference operator*(){return link->get_value();}
  const reference operator*() const {return link->get_value();}

  iterator& operator++(){link = link->next(); return *this;}
  iterator& operator--(){link = link->prev(); return *this;}
  iterator operator++(int a){auto old = link; link = link->next(); return old;}
  iterator operator--(int a){auto old = link; link = link->prev(); return old;}
  iterator& operator+(int a){ for (int i = 0; i < a; ++ i) this->operator++(); return *this;}

  Link<value_type>* get_link() {return link;}
private:
  Link<value_type>* link;
};


template <typename T> List<T>::List() {
  this->first = new Link<T>();
  this->last = new Link<T>();

  first->set_next(this->last);
  last->set_prev(this->first);
}
template <typename T> List<T>::List(std::initializer_list<T> lst) : List() {
  for (const T& el : lst) {
    push_back(el);
  }
}

template <typename T> List<T>::~List() {
  Link<T>* temp = this->first;
  for (Link<T>* current = temp; current != nullptr; current = temp) {
    temp = temp->next();
    delete current;
  }
}

template <typename T> void List<T>::pop_back() {
  delete this->end().operator--().get_link()->erase();
}

template <typename T> void List<T>::pop_front() {
  delete this->begin().get_link()->erase();
}

template <typename T> T &List<T>::front() {
  return begin().get_link()->get_value();
}

template <typename T> T &List<T>::back() {
  if (first->next() == last) return *this->push_back(T{});

  return end().operator--().get_link()->get_value();
}

template <typename T> typename List<T>::iterator List<T>::erase(iterator it) {
  return it.get_link()->erase();
}

template <typename T>  List<T>::iterator List<T>::push_back(T && el) {
  return Link<T>::bad_insert_static(last->prev(),std::move(el));
}

template <typename T>
 List<T>::iterator List<T>::push_back(const T & el) {
  return Link<T>::bad_insert_static(last->prev(),el);
}

template <typename T> typename List<T>::iterator List<T>::push_front(T && el) {
  return Link<T>::bad_insert_static(first,
    std::move(el));
}

template <typename T>
typename List<T>::iterator List<T>::push_front(const T & el) {
  T copy_el = el;
  return Link<T>::bad_insert_static(first,
    std::move(copy_el));
}

template <typename T>
typename List<T>::iterator List<T>::insert(T && el, typename List<T>::iterator prev) {
  return Link<T>::bad_insert_static(prev.get_link(),
    std::move(el));
}

template <typename T>
typename List<T>::iterator List<T>::insert(const T & el, typename List<T>::iterator prev) {
  T copy_el = el;
  return Link<T>::bad_insert_static(prev.get_link(),
    std::move(copy_el));
}

template <typename T>
List<T>::iterator List<T>::begin() {
  return this->first->next();
}

/*template <typename T> typename List<T>::iterator List<T>::end()  {
  return this->last;
}*/

template <typename T> typename List<T>::iterator List<T>::begin() const {
  return this->first->next();
}
template <typename T>  typename List<T>::iterator List<T>::end() const {
  return this->last;
}

template <typename T> List_v2<T>::List_v2(): first(nullptr) {}

template <typename T>
List_v2<T>::List_v2(std::initializer_list<value_type> lst) : List_v2() {
  for (const T& el : lst) {
    push_back(el);
  }
}

template <typename T> List_v2<T>::~List_v2() {
  Link<T>* temp = this->first;
  for (Link<T>* current = temp; current != nullptr; current = temp) {
    temp = temp->next();
    delete current;
  }
}

template <typename T> void List_v2<T>::pop_back() {
  if (begin() == end()) return;

  iterator it = begin();
  for (;it.get_link()->next() != nullptr; ++it){}

  delete it.get_link()->erase();
}

template <typename T> void List_v2<T>::pop_front() {
  if (begin() == end()) return;
  auto new_begin = begin().get_link()->next();
  delete this->begin().get_link()->erase();
  first = new_begin;
}

template <typename T> typename List_v2<T>::reference List_v2<T>::front() {
  return begin().operator*();
}

template <typename T> typename List_v2<T>::reference List_v2<T>::back() {
  iterator it = begin();
  for (;it.get_link()->next() != end().get_link(); ++it){}

  return  *it;
}

template <typename T>
typename List_v2<T>::reference List_v2<T>::front() const {
  return begin().operator*();
}

template <typename T> typename List_v2<T>::iterator List_v2<T>::back() const {
  iterator it = begin();
  for (;it.get_link()->next() != end().get_link(); ++it){}

  return  it;
}

template <typename T>
typename List_v2<T>::iterator List_v2<T>::erase(iterator iter) {
  iterator res = begin();
  for (; res != end(); ++res) {
    if (res == iter) break;
  }

  return res == end() ? res : res.get_link()->erase();
}

template <typename T>
typename List_v2<T>::iterator List_v2<T>::push_back(T && el) {
  if (begin() == end()) {
    first = new Link<T>(std::move(el));
    return first;
  }

  Link<T>* last_node = begin().get_link();
  for (; last_node->next() != nullptr; last_node = last_node->next()) {}

  auto* new_node = new Link<T>(std::move(el),last_node);
  last_node->set_next(new_node);

  return new_node;
}

template <typename T>
typename List_v2<T>::iterator List_v2<T>::push_back(const T& el) {
  return this->push_back(T{el});
}

template <typename T>
typename List_v2<T>::iterator List_v2<T>::push_front(const T& el) {
  auto* new_el = new Link<T> (T(el),nullptr,first);
  first = new_el;
  return new_el;
}

template <typename T>
typename List_v2<T>::iterator List_v2<T>::insert(const T& el, iterator prev) {
  T copy_el = el;
  return Link<T>::good_insert_static(prev.get_link(),
    std::move(copy_el));
}

template <typename T>
typename List_v2<T>::iterator List_v2<T>::push_front(T && el) {
  auto* new_el = new Link<T> (std::move(el),nullptr,first);
  first = new_el;
  return new_el;
}


template <typename T>
typename List_v2<T>::iterator List_v2<T>::insert(T && el, iterator prev) {
  return Link<T>::good_insert_static(prev.get_link(),
  std::move(el));
}



template <typename T> typename List_v2<T>::iterator List_v2<T>::begin() {
  return this->first;
}

template <typename T> typename List_v2<T>::iterator List_v2<T>::begin() const {
  return this->first;
}

template <typename T> typename List_v2<T>::iterator List_v2<T>::end() const {
  return nullptr;
}

template <typename T>
[[nodiscard]] Link<T> *Link<T>::bad_insert_static(Link *prev, T &&el) {
  Link * result = new Link(std::move(el));
  result->bad_insert(prev);
  return result;
}

template <typename T>
Link<T> *Link<T>::bad_insert_static(Link *prev, const T &el) {
  T copy_el = el;
  Link * result = new Link(std::move(copy_el));
  result->bad_insert(prev);
  return result;
}

template <typename T>
Link<T> *Link<T>::good_insert_static(Link *prev, T &&el) {
  T copy_el = el;
  Link * result = new Link(std::move(copy_el));
  result->good_insert(prev);
  return result;
}

template <typename T>
Link<T> *Link<T>::good_insert_static(Link *prev, const T &el) {
  T copy_el = el;
  Link * result = new Link(std::move(copy_el));
  result->good_insert(prev);
  return result;
}

template <typename T> Link<T> *Link<T>::good_insert(Link *prev) {
  auto next = prev->next();

  prev->set_next(this);
  if (next) next->set_prev(this);

  this->set_next(next);
  this->set_prev(prev);

  return this;
}

template <typename T>
Link<T> *Link<T>::bad_insert(Link *prev) {
  auto next = prev->next();
  if (!next) {  /// TODO This point is critical and bad
    next = prev;
    prev = prev->prev();
  } // right side edge

  prev->set_next(this);
  next->set_prev(this);
  this->set_next(next);
  this->set_prev(prev);
  return this;


}


template <typename T> Link<T> * Link<T>::erase() {
  if (this->next()) this->next()->set_prev(this->prev());
  if (this->prev()) this->prev()->set_next(this->next());
  this->set_next(nullptr);
  this->set_prev(nullptr);
  return this;
}






}