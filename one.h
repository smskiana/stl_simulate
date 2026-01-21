#pragma once
#include"besic\sen_wrd_manger.h"
#include"besic\optimize_manager.h"
#include"besic\caculate.h"
#include<algorithm>
#include<list>
#include<unordered_map>
using namespace std;
/*

template<typename T>
class ComFind
{
	struct Node;
public:
	ComFind()=default;
	~ComFind()=default;
	bool combine(std::shared_ptr<vert<T>> a, std::shared_ptr<vert<T>> b){
		int x = source[a.get()]->n,y= source[b.get()]->n;
		if (source[a.get()] != source[b.get()]) {
			if (source[a.get()]->n >= source[b.get()]->n) {
				root[a.get()]->self->Add_Child(root[b.get()]->self);
				source[b.get()] = source[a.get()];
				if (++(source[a.get()]->n) >= source.size() - 1) return true;
				else return false;
			}
			else
			{
				root[b.get()]->self->Add_Child(root[a.get()]->self);
				source[a.get()] = source[b.get()];
				if (++(source[b.get()]->n) >= source.size() - 1) return true;
				else return false;
			}
		}
		return true;
	}
	void add(std::shared_ptr<vert<T>> val, int n) { 
		source[val.get()] = make_shared<Node>(*(val->value), n);
		root[val.get()] = source[val.get()];
	};
	size_t size() const { return source.size(); }
	shared_ptr<ListTree<T>> get_result(){ 
		return source.begin()->second->self;
	};
private:
	struct Node
	{
	public:
		shared_ptr<ListTree<T>> self;
		int n=0;
		Node(const T& val, int n) :n(n) {		
			self = ListTree<T>::create(val);
		}
		Node() = default;
	};
	unordered_map<vert<T>*,std::shared_ptr<Node>> source,root;
	
};
template<typename T>
shared_ptr<ListTree<T>> kruskal(Garph<T>& G) {
	sort(G.get_edge_table().begin(), G.get_edge_table().end()
		, [](const shared_ptr<edge<int>>& a, const shared_ptr<edge<int>>& b){
			return a->weight < b->weight; });

	ComFind<T> com_find;
	for (std::shared_ptr<vert<T>> v:G.get_vert_table())
	{
		com_find.add(v,0);
	}
	for (std::shared_ptr<edge<T>> e:G.get_edge_table())
	{
		if (com_find.combine(e->begin, e->end)) break;
	}
	shared_ptr<ListTree<T>> a = com_find.get_result();

	return a;
}
*/
void sen_wrd();
void opt_word();
void cacul();
void work_0();
