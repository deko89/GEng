#ifndef MassivPtr_H
#define MassivPtr_H

#include <vector>
#include <utility>

/// Массив указателей.
template<class C> class MassivPtr: public std::vector<C*>
{   public:
    typedef std::vector<C*> Base;
	MassivPtr() {}
	~MassivPtr() { clear(); }
	C* Add() { C* p = new C;   Base::push_back(p);   return p; }
	C* Add(C* p) { Base::push_back(p);   return p; }
	template<typename T = C, typename... Arg>
	T& Make(Arg&&... arg)
	{	T* p = new T(std::forward<Arg>(arg)...);
		Base::push_back(p);
		return *p;
	}
	void clear()
	{
		for (C* e: *this) delete e;
		Base::clear();
	}
	void Del(C* p)
	{	std::erase(*this, p);
		delete p;
	}

	// Запрет копирования.
	MassivPtr(const MassivPtr&) = delete;
	MassivPtr& operator= (const MassivPtr& B) = delete;

    // Запрет перемещения.
    MassivPtr(MassivPtr&&) = delete;
    MassivPtr& operator=(MassivPtr&&) = delete;

	typename Base::iterator erase(typename Base::const_iterator i) = delete;
	typename Base::iterator erase(typename Base::const_iterator first, typename Base::const_iterator last) = delete;
};

#endif
