//
// Created by Dmytrenko Kyrylo on 23.07.2026.
//

module;
#include "../error.h"

#include <iostream>
#include <ranges>
#include <vector>

export module chapter18.vector;

export namespace ch18::vector {

template <typename T> struct allocator {
  virtual ~allocator() = default;

  virtual T *allocate(int size) = 0;
  virtual T *allocate() { return allocate(1); }
  /*virtual T* allocate(T&& init_val) { T* result = allocate();
   * std::construct_at(result,std::move(init_val)); return result; }*/

  virtual void destroy(T *element) { element->~T(); }

  virtual void deallocate_and_destroy(T *elements,
                                      int size_initialized_elements) = 0;
  virtual void deallocate_and_destroy(T *element) {
    deallocate_and_destroy(element, 1);
  }

  virtual void just_deallocate(T *elements) = 0;
};

template <typename T> struct simple_allocator : allocator<T> {
  using allocator<T>::allocate;
  using allocator<T>::deallocate_and_destroy;

  T *allocate(int size) override {
    return static_cast<T *>(malloc(size * sizeof(T)));
  }

  void deallocate_and_destroy(T *elements,
                              int size_initialized_elements) override {
    if constexpr (!std::is_trivially_destructible_v<T>) {
      for (int i = size_initialized_elements - 1; i >= 0; --i) {
        allocator<T>::destroy(&elements[i]);
      }
    }

    free(elements);
  }

  void just_deallocate(T *elements) override { free(elements); }
};

template <typename T> struct new_allocator : allocator<T> {
  using allocator<T>::allocate;
  using allocator<T>::deallocate_and_destroy;

  T *allocate(int size) override {
    return static_cast<T *>(::operator new(size * sizeof(T)));
  }

  void deallocate_and_destroy(T *elements,
                              int size_initialized_elements) override {
    if constexpr (!std::is_trivially_destructible_v<T>) {
      for (int i = size_initialized_elements - 1; i >= 0; --i)
        allocator<T>::destroy(&elements[i]);
    }

    ::operator delete(elements);
  }

  void just_deallocate(T *elements) { ::operator delete(elements); }
};




template <typename T, typename A = simple_allocator<T>>
struct Simple_vector {
  Simple_vector();
  Simple_vector(int sz, T def = T{});
  Simple_vector(std::initializer_list<T> lst);
  ~Simple_vector();

  Simple_vector(const Simple_vector &v);
  Simple_vector(Simple_vector &&v) noexcept;

  Simple_vector &operator=(const Simple_vector &v);
  Simple_vector &operator=(Simple_vector &&v) noexcept;

  void reserve(int new_alloc);
  void reverse();
  void resize(int new_size, T def = T{});
  void push_back(const T &new_el);
  void push_back(T &&new_el);

  [[nodiscard]] int size() const { return sz; }

  T &operator[](int i);
  const T &operator[](int i) const;

  [[nodiscard]] T *begin() const { return elements; } // iteration support
  [[nodiscard]] T *end() const { return elements + sz; }

private:
  A allocator;
  T *elements = nullptr;
  int sz = 0;
  T *space = nullptr;
};


template <typename T>
struct Simplest_vector {
  Simplest_vector(){}

  ~Simplest_vector() {
    if (impl == nullptr) return;
    this->impl->~Simple_vector();
    operator delete(impl);
  }

  Simple_vector<T>* operator->() {
    if (impl) return impl;

      // TODO creating 4 elements. Why?
    impl = static_cast<Simple_vector<T> *>(operator new(sizeof(Simple_vector<T>)));
    std::construct_at(impl);


    return impl;
  }


private:
  Simple_vector<T>* impl = nullptr;
};

// template <typename T, typename A = new_allocator<T>>
template <typename T, typename A = simple_allocator<T>>
// template <typename T, typename A = allocator<T>>
struct Vector {
  using iterator = T*;
  using value_type = T;
  using difference_type = std::ptrdiff_t;
  using reference = T&;
  using pointer = T*;
  using iterator_category = std::forward_iterator_tag;

  Vector();
  Vector(int sz, T def = T{});
  Vector(std::initializer_list<T> lst);
  Vector(std::span<T>&& sp);
  ~Vector();

  Vector(const Vector &v);
  Vector(Vector &&v) noexcept;

  Vector &operator=(const Vector &v);
  Vector &operator=(Vector &&v) noexcept;

  void reserve(int new_alloc);
  void reverse();
  void resize(int new_size, T def = T{});
  void push_back(const T &new_el);
  void push_back(T &&new_el);
  void insert(iterator left_pos,const T &new_el);
  void insert(iterator left_pos, T &&new_el);

  [[nodiscard]] int size() const { return sz; }

  T &operator[](int i);
  const T &operator[](int i) const;

  [[nodiscard]] iterator begin() const { return elem; } // iteration support
  [[nodiscard]] iterator end() const { return elem + sz; }
  reference back() const {return elem + sz - 1;}

protected:
  A allocator;
  int sz = 0;
  int cap = 0;
  T *elem = nullptr;
};

template <typename T,
  typename PA = simple_allocator<T*>>
struct PVector {
  using iterator = T**;
  using value_type = T*;
  using difference_type = std::ptrdiff_t;
  using reference = T*&;
  using pointer = T**;
  using iterator_category = std::forward_iterator_tag;


  PVector() = delete;
  PVector(int _cap): sz(0), cap(_cap), elem(p_allocator.allocate(cap)){}

  PVector(std::initializer_list<T> lst);
  PVector(std::initializer_list<T*> lst);
  ~PVector();

  void reserve(int new_alloc);
  void resize(int new_size, T def = T{});

  void push_back(T &&new_el);
  void push_back(T * existed_el);

  void insert(T* left_pos, T &&new_el);

  [[nodiscard]] int size() const { return sz; }



  [[nodiscard]] iterator begin() const { return elem; } // iteration support
  [[nodiscard]] iterator end() const { return elem + sz; }
  reference back() const {return elem + sz - 1;}

  reference operator[](int i);
  const reference operator[](int i) const;

protected:
  void set_elem(iterator new_el) { elem = new_el;}
  void set_zero_sz() { sz = 0;}
  void set_zero_cap() { cap = 0;}

private:
  PA p_allocator;
  int sz = 0;
  int cap = 0;
  iterator elem = nullptr;
};

template<typename T, typename PA = simple_allocator<T*>>
struct PVector_null :  PVector<T,PA> {
  using iterator = T**;
  using value_type = T*;
  using difference_type = std::ptrdiff_t;
  using reference = T*&;
  using pointer = T**;
  using iterator_category = std::forward_iterator_tag;

  using PVector<T,PA>::PVector;

  using PVector<T,PA>::begin;
  using PVector<T,PA>::end;

  void disable_deallocate() {
    PVector<T,PA>::set_elem(nullptr);
    PVector<T,PA>::set_zero_cap();
    PVector<T,PA>::set_zero_sz();
  }
};

template <typename T, typename PA = simple_allocator<T*>>
struct Ownership_vector {
  using iterator = T**;
  using value_type = T*;
  using difference_type = std::ptrdiff_t;
  using pointer = T**;
  using iterator_category = std::forward_iterator_tag;
  using reference = T*&;

  Ownership_vector() = delete;
  Ownership_vector(std::initializer_list<T> lst);
  Ownership_vector(std::initializer_list<T*> lst);
  ~Ownership_vector();

  void reserve(int new_alloc);
  void resize(int new_size, T def = T{});

  void push_back(T &&new_el);
  void push_back(T* existed_el, bool is_owner);

  void insert(iterator left_pos, T &&new_el);

  [[nodiscard]] int size() const { return p_vec->size(); }



  [[nodiscard]] iterator begin() const { return p_vec->begin(); } // iteration support
  [[nodiscard]] iterator end() const { return p_vec->end(); }
  reference back() const {return p_vec->end();}

  T* operator[](int i);
  T* operator[](int i) const;


private:
  PVector_null<T,PA> * p_vec;
  PVector<T,PA> * vec_to_deallocate;


};

template <typename T, typename PA = simple_allocator<T*>>
struct OVector {
  using iterator = T**;
  using value_type = T*;
  using difference_type = std::ptrdiff_t;
  using pointer = T**;
  using iterator_category = std::forward_iterator_tag;
  using reference = T*&;

  OVector() = delete;
  OVector(std::initializer_list<T> lst);
  ~OVector();

  void reserve(int new_alloc);
  void resize(int new_size, T def = T{});

  void push_back(T &&new_el);
  void push_back(T* existed_el);

  void insert(T* left_pos, T &&new_el);

  [[nodiscard]] int size() const { return p_vec->size(); }



  [[nodiscard]] iterator begin() const { return p_vec->begin(); } // iteration support
  [[nodiscard]] iterator end() const { return p_vec->end(); }
  reference back() const {return p_vec->end();}

  T& operator[](int i);
  T& operator[](int i) const;


private:
  PVector<T,PA> * p_vec;

};

template <typename T, typename A = new_allocator<T>>
void print_v(const Vector<T, A> &v, const std::string &intro = "");

template <typename T, typename A = new_allocator<T>>
Vector<T, A> create_v(std::initializer_list<T> elements);

template <typename T, typename A = new_allocator<T>>
std::ostream &operator<<(std::ostream &os, const Vector<T, A> &v);

template <typename T, typename A = new_allocator<T>>
std::istream &operator>>(std::istream &is, Vector<T, A> &v);

template <typename T> void add(Vector<T> &v1, const Vector<T> &v2);

template <typename T, typename U>
  requires std::convertible_to<T, double> && std::convertible_to<U, double>
double sum_multiply(const Vector<T> &vt, const Vector<U> &vu); // ex 2

} // namespace ch18::vector

namespace ch18::vector {

template <typename T, typename A> Vector<T, A>::~Vector() {
  allocator.deallocate_and_destroy(elem, sz);
  elem = nullptr;
}

template <typename T, typename A>
Simple_vector<T, A>::Simple_vector() = default;


template <typename T, typename A>
Simple_vector<T, A>::Simple_vector(int sz, T def)
    : elements(allocator.allocate(sz * 2)), sz(sz), space(elements + sz) {
  for (int i = 0; i < sz; ++i) {
    std::construct_at(elements + i, def);
  }
}


template <typename T, typename A>
Simple_vector<T, A>::Simple_vector(std::initializer_list<T> lst)
    : sz(static_cast<int>(lst.size())), elements(allocator.allocate(sz)),
      space(elements + sz) {
  int iterator = 0;

  for (const T &val : lst) {
    std::construct_at(elements + iterator, val);
    ++iterator;
  }
}


template <typename T, typename A> Simple_vector<T, A>::~Simple_vector() {
  allocator.deallocate_and_destroy(elements,sz);
  elements = nullptr;
  space = nullptr;
}


template <typename T, typename A>
Simple_vector<T, A>::Simple_vector(const Simple_vector &v) {
  sz = v.sz;
  int space_count = v.space - v.elements;
  elements = allocator.allocate(space_count);
  space = elements + space_count;
  std::uninitialized_copy(v.elements, v.elements + sz, elements);
}


template <typename T, typename A>
Simple_vector<T, A>::Simple_vector(Simple_vector &&v) noexcept
  : elements(v.elements), sz(v.size()), space(v.space) {
    v.elements = nullptr;
    v.sz = 0;
    v.space = 0;
}


template <typename T, typename A>
Simple_vector<T, A> &Simple_vector<T, A>::operator=(const Simple_vector &v)
{
  sz = v.sz;
  int space_count = v.space - v.elements;
  elements = allocator.allocate(space_count);
  space = elements + space_count;
  std::uninitialized_copy(v.elements, v.elements + sz, elements);
  return *this;
}


template <typename T, typename A>
Simple_vector<T, A> &
Simple_vector<T, A>::operator=(Simple_vector &&v) noexcept {
  elements = v.elements;
  sz = v.sz;
  space = v.space;
  v.elements = nullptr;
  v.sz = 0;
  v.space = 0;

  return *this;
}


template <typename T, typename A>
void Simple_vector<T, A>::reserve(int new_alloc) {
  int cap = space - elements;
  if (new_alloc <= cap)
    return;

  T *new_array = allocator.allocate(new_alloc);

  std::uninitialized_move(elements, space, new_array);

  // TODO may be errors because elements have been uninitialized after move
  allocator.deallocate_and_destroy(elements, sz);


  elements = new_array;
  space = elements + new_alloc;
}


template <typename T, typename A> void Simple_vector<T, A>::reverse() {
  T *result = allocator.allocate(space - elements);

  for (int i = 0; i < this->sz; ++i) {
    std::construct_at(result + (sz - (i + 1)), elements[i]);
  }

  allocator.deallocate_and_destroy(elements, sz);
  elements = result;
}


template <typename T, typename A>
void Simple_vector<T, A>::resize(int new_size, T def) {
  if (new_size < (space - elements)) return;

  reserve(new_size);

  for (int i = sz; i < new_size; ++i)
    std::construct_at(elements + i, def);

  sz = new_size;
  space = elements + sz;
}


template <typename T, typename A>
void Simple_vector<T, A>::push_back(const T &new_el) {
  int cap = space - elements;
  if (sz == cap)
    reserve(cap == 0 ? 1 : sz * 2);

  std::construct_at(elements + sz, new_el);
  ++sz;
}


template <typename T, typename A>
void Simple_vector<T, A>::push_back(T &&new_el) {
  int cap = space - elements;
  if (sz == cap)
    reserve(cap == 0 ? 1 : sz * 2);

  *(elements + sz) = std::move(new_el);
  ++sz;
}


template <typename T, typename A> T &Simple_vector<T, A>::operator[](int i) {
  if (i >= sz || i < 0)
    error("bad iterator");

  return elements[i];
}


template <typename T, typename A>
const T &Simple_vector<T, A>::operator[](int i) const {
  if (i >= sz || i < 0)
    error("bad iterator");

  return elements[i];
}


template <typename T, typename A> Vector<T, A>::Vector() : sz(0), cap(4 * 2) {
  elem = allocator.allocate(cap);
  for (int i = 0; i < sz; ++i) {
    std::construct_at(elem + i);
  }
}

template <typename T, typename A>
Vector<T, A>::Vector(std::initializer_list<T> lst)
    : sz(static_cast<int>(lst.size())), cap(sz), elem(allocator.allocate(cap)) {
  int iterator = 0;

  for (const T &val : lst) {
    std::construct_at(elem + iterator, val);
    ++iterator;
  }
}
template <typename T, typename A> Vector<T, A>::Vector(std::span<T>&& sp) :
  sz(static_cast<int>(sp.size())), cap(sz), elem(allocator.allocate(cap)) {
        int iterator = 0;

        for (const T &val : sp) {
          std::construct_at(elem + iterator, val);
          ++iterator;
        }
}
template <typename T, typename A>
Vector<T, A>::Vector(const Vector &v)
    : sz(v.size()), cap(v.cap), elem(allocator.allocate(cap)) {
  std::uninitialized_copy(v.elem, v.elem + v.size(), elem);
}

template <typename T, typename A>
Vector<T, A>::Vector(Vector &&v) noexcept
    : sz(v.size()), cap(v.cap), elem(v.elem) {
  v.elem = nullptr;
  v.sz = 0;
  v.cap = 0;
}

template <typename T, typename A>
Vector<T, A> &Vector<T, A>::operator=(const Vector &v) {
  if (&v == this)
    return *this;

  if (v.cap <= cap) {
    std::copy(v.elem, v.elem + v.sz, elem);
    sz = v.sz;
    return *this;
  }

  T *new_array = allocator.allocate(v.cap);
  std::uninitialized_copy(v.elem, v.elem + v.sz, new_array);

  allocator.deallocate_and_destroy(elem, sz);
  cap = v.cap;
  sz = v.sz;

  elem = new_array;

  return *this;
}

template <typename T, typename A>
Vector<T, A> &Vector<T, A>::operator=(Vector &&v) noexcept {
  //allocator.deallocate(elem, sz);
  allocator.deallocate_and_destroy(elem, sz);
  sz = v.sz;
  cap = v.cap;

  elem = v.elem;

  v.elem = nullptr;
  v.sz = 0;
  v.cap = 0;

  return *this;
}

template <typename T, typename A> void Vector<T, A>::reserve(int new_alloc) {
  if (new_alloc <= cap)
    return;

  T *new_array = allocator.allocate(new_alloc);

  std::uninitialized_move(elem, elem + sz, new_array);

  // TODO may be errors because elements have been uninitialized after move
  allocator.deallocate_and_destroy(elem, sz);

  elem = new_array;
  cap = new_alloc;
}

template <typename T, typename A> void Vector<T, A>::reverse() {
  T *result = allocator.allocate(cap);

  for (int i = 0; i < this->sz; ++i) {
    std::construct_at(result + (sz - (i + 1)), elem[i]);
  }

  allocator.deallocate_and_destroy(elem, sz);
  elem = result;
}

template <typename T, typename A>
void Vector<T, A>::resize(int new_size, T def) {
  reserve(new_size);

  for (int i = sz; i < new_size; ++i)
    std::construct_at(elem + i, def);

  sz = new_size;
}

template <typename T, typename A>
void Vector<T, A>::push_back(const T &new_el) {
  if (sz == cap)
    reserve(cap == 0 ? 1 : sz * 2);

  std::construct_at(elem + sz, new_el);
  ++sz;
}
template <typename T, typename A> void Vector<T, A>::push_back(T &&new_el) {
  if (sz == cap)
    reserve(cap == 0 ? 1 : sz * 2);

  *(elem + sz) = std::move(new_el);
  ++sz;
}

/// TODO need to refactor
template <typename T, typename A>
void Vector<T, A>::insert(iterator left_pos, const T &new_el) {
  iterator temp = elem;
  const int right_sz = (elem + sz) - left_pos;
  const int left_sz = sz - right_sz;
  if (sz == cap) {
    temp = allocator.allocate(sz == 0 ? 8 : cap * 2);
    cap = cap * 2;
    std::uninitialized_move(elem,elem+sz,temp);
    allocator.deallocate_and_destroy(elem,sz);

    elem = temp;
  }

  for (iterator it = (elem + sz) - 1 ; it > elem + left_sz; --it) {
    //*(it+1) = *it;
    *(it+1) = std::move(*it);
  }


  std::construct_at(elem + left_sz + 1,new_el);
  ++sz;

}

template <typename T, typename A>
void Vector<T, A>::insert(iterator left_pos, T &&new_el) {
  insert(left_pos,new_el);
}

template <typename T, typename A>
const T &Vector<T, A>::operator[](int i) const {
  if (i >= sz || i < 0)
    error("bad iterator");

  return elem[i];
}

template <typename T, typename PA>
PVector<T, PA>::PVector(std::initializer_list<T> lst)   : sz(static_cast<int>(lst.size())),
cap(sz*2), elem(p_allocator.allocate(cap)) {

  int i = 0;

  for (const T &val : lst) {
    T* new_obj = new T{val};
    std::construct_at(elem + i, new_obj);
    ++i;
  }
}

template <typename T, typename PA>
PVector<T, PA>::PVector(std::initializer_list<T *> lst)   :
    sz(static_cast<int>(lst.size())),
    cap(sz*2), elem(p_allocator.allocate(cap)) {

  int i = 0;

  for (T * val : lst) {
    std::construct_at(elem + i, val);
    ++i;
  }
}

template <typename T, typename PA> PVector<T, PA>::~PVector() {
  for (int i = 0; i < sz; ++i) {
    delete elem[i];
    elem[i] = nullptr;
  }
  p_allocator.deallocate_and_destroy(elem,sz);
  elem = nullptr;
}

template <typename T, typename PA>
void PVector<T, PA>::reserve(int new_alloc) {
  if (new_alloc <= cap)
    return;

  iterator new_array = p_allocator.allocate(new_alloc);

  std::uninitialized_move(elem, elem + sz, new_array);


  p_allocator.deallocate_and_destroy(elem, sz);

  elem = new_array;
  cap = new_alloc;
}


template <typename T, typename PA>
void PVector<T, PA>::resize(int new_size, T def) {
  reserve(new_size);

  for (int i = sz; i < new_size; ++i)
    std::construct_at(elem + i, new T {def});

  sz = new_size;
}

template <typename T, typename PA> void PVector<T, PA>::push_back(T &&new_el) {
  if (sz == cap)
    reserve(cap == 0 ? 1 : sz * 2);

  *(elem + sz) = new T {std::move(new_el)};
  ++sz;
}
template <typename T, typename PA>
void PVector<T, PA>::push_back(T *existed_el) {
  if (sz == cap)
    reserve(cap == 0 ? 1 : sz * 2);

  *(elem + sz) = existed_el;
  ++sz;
}

template <typename T, typename PA>
void PVector<T, PA>::insert(T *left_pos, T &&new_el) {}

template <typename T, typename PA>
typename PVector<T, PA>::reference PVector<T, PA>::operator[](int i) {
  return elem[i];
}
template <typename T, typename PA>
typename PVector<T, PA>::reference PVector<T, PA>::operator[](int i) const {
  return elem[i];
}

template <typename T, typename PA>
Ownership_vector<T, PA>::Ownership_vector(std::initializer_list<T> lst) {
  p_vec = new PVector_null<T,PA>(lst);
  vec_to_deallocate = new PVector<T, PA>(lst.size()*2);

  for (auto el : *p_vec) {
      vec_to_deallocate->push_back(el);
  }
}

template <typename T, typename PA>
Ownership_vector<T, PA>::Ownership_vector(std::initializer_list<T *> lst) {
  p_vec = new PVector_null<T, PA>(lst);
  vec_to_deallocate = new PVector<T, PA>(lst);
}

template <typename T, typename PA>
void Ownership_vector<T, PA>::push_back(T &&new_el) {}
template <typename T, typename PA>
void Ownership_vector<T, PA>::push_back(T *existed_el, bool is_owner) {}
template <typename T, typename PA>
void Ownership_vector<T, PA>::insert(iterator left_pos, T &&new_el) {}

template <typename T, typename PA>
Ownership_vector<T, PA>::~Ownership_vector() {
  p_vec->disable_deallocate();
  delete p_vec;
  delete vec_to_deallocate;
}

template <typename T, typename PA>
void Ownership_vector<T, PA>::reserve(int new_alloc) {
  vec_to_deallocate->reserve(new_alloc);
  p_vec->reserve(new_alloc);
}

template <typename T, typename PA>
void Ownership_vector<T, PA>::resize(int new_size, T def) {
  int old_sz = size();
  p_vec->resize(new_size,def);

  for (int i = old_sz; i < new_size; ++i) {
    vec_to_deallocate->push_back(p_vec->operator[](i));
  }
}


template <typename T, typename PA>
T* Ownership_vector<T, PA>::operator[](int i) {
  return p_vec->operator[](i);
}

template <typename T, typename PA>
T* Ownership_vector<T, PA>::operator[](int i) const {
  return p_vec->operator[](i);
}

template <typename T, typename PA>
OVector<T, PA>::OVector(std::initializer_list<T> lst) {
  p_vec = new PVector<T,PA>(lst);
}

template <typename T, typename PA> OVector<T, PA>::~OVector() {
  delete p_vec;
  p_vec = nullptr;
}

template <typename T, typename PA>
void OVector<T, PA>::reserve(int new_alloc) {
  p_vec->reserve(new_alloc);
}

template <typename T, typename PA>
void OVector<T, PA>::resize(int new_size, T def) {
  p_vec->resize(new_size,def);
}

template <typename T, typename PA> void OVector<T, PA>::push_back(T &&new_el) {
  p_vec->push_back(std::move(new_el));
}
template <typename T, typename PA>
void OVector<T, PA>::push_back(T *existed_el) {
  p_vec->push_back(existed_el);
}

template <typename T, typename PA>
void OVector<T, PA>::insert(T *left_pos, T &&new_el) {
  p_vec->insert(left_pos,new_el);
}

template <typename T, typename A> Vector<T, A>::Vector(int s, T def) {
  if (s < 0)
    error("bad size");
  sz = s;
  elem = allocator.allocate(sz);
  cap = s;

  for (int i = 0; i < sz; ++i)
    std::construct_at(elem + i, def);
}

template <typename T, typename A> T &Vector<T, A>::operator[](int i) {
  if (i >= sz || i < 0)
    error("bad iterator");

  return elem[i];
}

template <typename T, typename A>
Vector<T, A> create_v(std::initializer_list<T> elements) {
  return Vector<T, A>(elements);
}

template <typename T, typename PA> T & OVector<T, PA>::operator[](int i) {
 // return *PVector<T, PA>::operator[](i);
  return *(p_vec->operator[](i));
}
template <typename T, typename PA>
  T & OVector<T, PA>::operator[](int i) const {
  // return *PVector<T, PA>::operator[](i);
  return *(p_vec->operator[](i));
}
template <typename T, typename A>
void print_v(const Vector<T, A> &v, const std::string &intro) {
  std::cout << intro;
  for (const auto &el : v) {
    std::cout << el << ' ';
  }
  std::cout << '\n';
}

template <typename T, typename A>
std::ostream &operator<<(std::ostream &os, const Vector<T, A> &v) {
  os << "{ ";
  for (const T &element : v) {
    os << element << ", ";
  }
  os << "\b\b }";

  return os;
}

template <typename T, typename A>
std::istream &operator>>(std::istream &is,
                         Vector<T, A> &v) { // { val, val, val} format.
  char separator;
  is >> separator;
  T temp;

  while (is && separator != '}') {
    is >> temp >> separator;
    v.push_back(temp);
  }

  return is;
}

template <typename T> void add(Vector<T> &v1, const Vector<T> &v2) {
  const int upper_limit = v1.size() <= v2.size() ? v1.size() : v2.size();
  for (int i = 0; i < upper_limit; ++i)
    v1[i] += v2[i];
}

template <typename T, typename U>
  requires std::convertible_to<T, double> && std::convertible_to<U, double>
double sum_multiply(const Vector<T> &vt, const Vector<U> &vu) {
  double result = 0;
  const int upper_limit = vt.size() <= vu.size() ? vt.size() : vu.size();

  for (int i = 0; i < upper_limit; ++i)
    result += static_cast<double>(vt[i]) * static_cast<double>(vu[i]);

  return result;
}
} // namespace ch18::vector