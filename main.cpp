#include"SingleHeap.h"
#include<string>
#include"Graph.h"
#include"DUS.h"
using namespace Tree;
using namespace std;

struct Task
{
private:
	int id;
	int priority;
	double arrival_time;
	double estimated_duration;
	string description;
public:
	Task(int id, int priority, double arrival_time, double estimated_duration)
		: id(id), priority(priority), arrival_time(arrival_time), estimated_duration(estimated_duration)
	{
	}
	bool operator<(const Task& task) const {
		if (priority == task.priority) {
			if (estimated_duration == task.estimated_duration) {
				return arrival_time < task.arrival_time;
			}
			return estimated_duration < task.estimated_duration;
		}
		return priority < task.priority;
	}
	bool operator>(const Task& task) const {
		if (priority == task.priority) {
			if (estimated_duration == task.estimated_duration) {
				return arrival_time > task.arrival_time;
			}
			return estimated_duration > task.estimated_duration;
		}
		return priority > task.priority;
	}
};


int main() {
	graph::Graph<int> a;
	a.addV(1);
	a.addV(2);
	a.addV(3);
	a.addV(4);
	a.heapAddE(a.getVertexes()[0], a.getVertexes()[1],5);
	a.heapAddE(a.getVertexes()[0], a.getVertexes()[2],2);
	a.heapAddE(a.getVertexes()[0], a.getVertexes()[3],4);
	a.heapAddE(a.getVertexes()[1], a.getVertexes()[2],3);
	a.heapAddE(a.getVertexes()[1], a.getVertexes()[3],4);
	a.heapAddE(a.getVertexes()[2], a.getVertexes()[3],0);
	DUS<int> f;
	f.getGraph(a);
	system("pause");
}