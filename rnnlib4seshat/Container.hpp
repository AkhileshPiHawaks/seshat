/*Copyright 2014 Francisco Alvaro

This file is part of SESHAT.

  SESHAT is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  SESHAT is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with SESHAT.  If not, see <http://gnu.org>.


This file is a modification of the RNNLIB original software covered by
the following copyright and permission notice:

*/
/*Copyright 2009,2010 Alex Graves

This file is part of RNNLIB.

RNNLIB is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

RNNLIB is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with RNNLIB.  If not, see <http://gnu.org>.*/

#ifndef _INCLUDED_Container_h
#define _INCLUDED_Container_h

#include <vector>
#include <set>
#include <utility>
#include <limits>
#include <cassert>
#include <boost/range/sub_range.hpp>
#include "Helpers.hpp"

template<class T> struct Vector;

// Explicitly qualified boost::sub_range to guarantee deterministic resolution
template<class T> struct View: public boost::sub_range<std::pair<T*, T*> > {
  View(std::pair<T*, T*>& p): boost::sub_range<std::pair<T*, T*> >(p) {}
  View(T* first = 0, T* second = 0):
      boost::sub_range<std::pair<T*, T*> >(std::make_pair(first, second)) {}
      
  View slice(int first = 0, int last = (std::numeric_limits<int>::max)()) {
    first = bound(first, 0, (int)this->size());
    if (last < 0) {
      last += (int)this->size();
    }
    last = bound(last, first, (int)this->size());
    return View(&((*this)[first]), &((*this)[last]));
  }
  View slice(std::pair<int, int>& r) {
    return slice(r.first, r.second);
  }
  
  // Fixed infinite self-recursion by explicitly calculating slices using const element bounds
  const View slice(int first = 0, int last = (std::numeric_limits<int>::max)()) const {
    int f = bound(first, 0, (int)this->size());
    int l = last;
    if (l < 0) {
      l += (int)this->size();
    }
    l = bound(l, f, (int)this->size());
    return View(const_cast<T*>(&((*this)[f])), const_cast<T*>(&((*this)[l])));
  }
  const View slice(std::pair<int, int>& r) const {
    return slice(r.first, r.second);
  }
  
  T& at(size_t i) {
    check(i < this->size(), "at(" + str(i) + ") called for view of size " + str(this->size()));
    return (*this)[i];
  }
  const T& at(size_t i) const {
    check(i < this->size(), "at(" + str(i) + ") called for view of size " + str(this->size()));
    return (*this)[i];
  }
  
  template<class R> const View<T>& operator =(const R& r) const {
    check(boost::size(r) == this->size(), "can't assign range " + str(r) + " to view " + str(*this));
    copy(r, *this);
    return *this;
  }
  
  // Replace obsolete macro loop with type-deduced standard iteration loop
  template<class T2> Vector<T2> to() const {
    Vector<T2> v;
    for (const T& t : *this) {
      v += boost::lexical_cast<T2>(t);
    }
    return v;
  }
};

template<class T> struct Vector: public std::vector<T> {
  Vector() { }
  Vector(const std::vector<T>& v): std::vector<T>(v) {}
  Vector(const View<const T>& v) {
    *this = v;
  }
  Vector(size_t n): std::vector<T>(n) {}
  Vector(size_t n, const T& t): std::vector<T>(n, t) {}
  
  // Implemented sequence push operators to match legacy framework behavior safely
  Vector<T>& operator+=(const T& val) {
    this->push_back(val);
    return *this;
  }
  
  Vector<T>& grow(size_t length) {
    this->resize(this->size() + length);
    return *this;
  }
  Vector<T>& shrink(size_t length) {
    this->resize((std::max)((size_t)0, this->size() - length));
    return *this;
  }
  void push_front(const T& t) {
    this->insert(this->begin(), t);
  }
  T& pop_front() {
    T& front_el = this->front();
    this->erase(this->begin());
    return front_el;
  }
  View<T> slice(int first = 0, int last = (std::numeric_limits<int>::max)()) {
    first = bound(first, 0, (int)this->size());
    if (last < 0) {
      last += (int)this->size();
    }
    last = bound(last, first, (int)this->size());
    return View<T>(&((*this)[first]), &((*this)[last]));
  }
  View<T> slice(std::pair<int, int>& r) {
    return slice(r.first, r.second);
  }
  const View<T> slice(int first = 0, int last = (std::numeric_limits<int>::max)()) const {
    int f = bound(first, 0, (int)this->size());
    int l = last;
    if (l < 0) {
      l += (int)this->size();
    }
    l = bound(l, f, (int)this->size());
    return View<T>(const_cast<T*>(&((*this)[f])), const_cast<T*>(&((*this)[l])));
  }
  const View<T> slice(std::pair<int, int>& r) const {
    return slice(r.first, r.second);
  }
  
  template<class R> Vector<T>& extend(const R& r) {
    size_t oldSize = this->size();
    grow(boost::size(r));
    copy(boost::begin(r), boost::end(r), this->begin() + oldSize);
    return *this;
  }
  Vector<T> replicate(size_t times) const {
    Vector<T> v;
    for (size_t i = 0; i < times; ++i) {
      v.extend(*this);
    }
    return v;
  }
  template<class R> Vector<T>& operator =(const R& r) {
    std::vector<T>::resize(boost::size(r));
    copy(r, *this);
    return *this;
  }
  
  // Replace obsolete macro loop with type-deduced standard iteration loop
  template<class T2> Vector<T2> to() const {
    Vector<T2> v;
    for (const T& t : *this) {
      v += boost::lexical_cast<T2>(t);
    }
    return v;
  }
};

template<class T> struct Set: public std::set<T> {
  Set() {}
  Set(const std::vector<T>& v) {
    *this = v;
  }
  Set(const View<T>& v) {
    *this = v;
  }
  Set& operator +=(const T& val) {
    this->insert(val);
    return *this;
  }
  template<class R> Set<T>& operator =(const R& r) {
    this->clear();
    return this->extend(r);
  }
  
  // Replace obsolete macro loop with type-deduced standard iteration loop
  template<class R> Set<T>& extend(const R& r) {
    for (const auto& val : r) {
      (*this) += val;
    }
    return *this;
  }
};

#endif