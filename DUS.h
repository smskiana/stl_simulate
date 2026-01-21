#pragma once
#include<unordered_map>
#include<algorithm>
#include<vector>
#include"ListTree.h"
#include"Graph.h"
#include<set>
template<typename T>
class DUS
{
public:
	using Vptr = graph::Vertex<T>*;
	using Eptr = typename graph::Graph<T>::Eptr;
	struct unit
	{
	public:
		typename std::vector<Tree::ListTree<T>>::iterator root;
		typename Tree::ListTree<T>::NodePos node;
		std::shared_ptr<size_t> size= std::make_shared<size_t>(1);
	};
private:
	std::vector<unit*> units;
	std::unordered_map<Vptr, unit*> lib;
	std::vector<Tree::ListTree<T>> trees;
public:
	~DUS() {
		for (auto& i : units)
		{
			delete i;
		}
	}
	void getGraph( graph::Graph<T>&);
	std::vector<Tree::ListTree<T>> getResult() { return trees; };
};

template<typename T>
inline void DUS<T>::getGraph(graph::Graph<T>& g)
{
	units.clear();
	lib.clear();
	trees.clear();

	g.turnHeap();
	std::vector<Eptr> Es = g.getEagle();
	std::vector<typename graph::Graph<T>::Vptr> Vs = g.getVertexes();
	trees.reserve(Vs.size());
	for (auto& i : Vs)
	{
		Tree::ListTree<T> tree(i->value);
		trees.push_back(tree);
		unit* w = new unit();
		w->root = trees.end() - 1;
		w->node = tree.rootPos();
		lib[i.get()] = w;
		units.push_back(w);		
	}
	Eptr e = Es[0];
	Vptr  x= e->getVertex_0().lock().get();
	Vptr  y= e->getVertex_1().lock().get();

	lib[y]->root->release();
	lib[y]->root = lib[x]->root;
	(lib[x]->root)->linkChild(lib[x]->node,lib[y]->node);
	*(lib[x]->size) = *(lib[x]->size) + *(lib[y]->size);
	lib[y]->size = lib[x]->size;

	for (size_t i = 0; i < Es.size()-1; i++)
	{
		std::pop_heap(Es.begin(),Es.end(), [](Eptr a, Eptr b) {
			return (*(b)) < (*(a));
			});
		Es.pop_back();
		e = Es[0];
	    x = e->getVertex_0().lock().get();
		y = e->getVertex_1().lock().get();
		if (lib[y]->root == lib[x]->root) {
			continue;
		}
		else
		{
			if (lib[x]->size >= lib[y]->size) {
				lib[y]->root->release();
				lib[y]->root = lib[x]->root;
				(lib[x]->root)->linkChild(lib[x]->node, lib[y]->node);
				*(lib[x]->size) = *(lib[x]->size) + *(lib[y]->size);
				lib[y]->size = lib[x]->size;
				if ((*lib[x]->size) == Vs.size()) break;
			}
			else
			{
				lib[x]->root->release();
				lib[x]->root = lib[y]->root;
				(lib[y]->root)->linkChild(lib[y]->node, lib[x]->node);
				*(lib[y]->size) = *(lib[x]->size) + *(lib[y]->size);
				lib[x]->size = lib[y]->size;
				if ((*lib[x]->size) == Vs.size()) break;
			}
		}
		
	}

	for (typename std::vector<Tree::ListTree<T>>::iterator n = trees.begin(); n !=trees.end(); )
	{
		if (n->rootPos() == nullptr) {
			n=trees.erase(n);
			if (n == trees.end()) break;
		}
		else
		{
			n++;
		}
	}
}

