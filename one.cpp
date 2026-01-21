#include "one.h"
#define DEBUG
using namespace std;
using namespace word;

void work_0()
{
	while (true)
	{
		cout << "欢迎使用此系统" << std::endl;
		int i;
		cout << "请选择功能:\n1：屏蔽敏感词，2：优化文本，3，参数计算器" << endl;
		// 读取 i 并处理错误输入
		while (!(std::cin >> i)) {
			std::cout << "输入无效，请输入数字（1或2/3）：";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		switch (i)
		{
		case 1:
			sen_wrd();
			break;
		case 2:
			opt_word();
			break;
		case 3:
			cacul();
			break;
		default:
			break;
		}
		std::cout << "是否退出主程序:\n1：是 0：否";
		while (!(std::cin >> i)) {
			std::cout << "输入无效，请输入数字（1或0）：";
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		if (i)break;
	}
}

void cacul()
{
	calculate& c = calculate::get_Instance();
	c.cal_sim();
}

void opt_word()
{
	optimize_manager& o_man = optimize_manager::get_instance();
	o_man.optimize_smul();
}

void sen_wrd()
{
	sen_wrd_manger& s_man = sen_wrd_manger::get_instance();
	s_man.simulate();
}
