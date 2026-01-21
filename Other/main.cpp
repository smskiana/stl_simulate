#include<stack>
#include<string>
#include<cctype>
#include <iostream>
#include<stdexcept>
#include <vector>
//字符串运算
//简单的例子：只考虑四则运算
// 支持doule类型 
// 不支持中文字符

//中缀转后缀
static  std::string* swich_to_postfix(const std::string& str) {
	 //预处理
	 
	 //栈
	 std::stack<char>* sta = new std::stack<char>();
	 //后缀字符串
	 std::string* post_str=new std::string();	
	size_t length =str.size();
	//遍历字符
	for (size_t i = 0; i < length; i++)
	{
		
		//处理数字（包括小数）：数直接进后缀字符串，不入栈
		while (isdigit(str[i]) || '.' == str[i])
		{
			//推入后缀字符串中一部分，并且向前挪动i
			post_str->push_back(str[i++]);
			//判断是否还是数的一部分
			if (!isdigit(str[i]) && '.' != str[i]) {
				//标记为两个数，方便后续处理
				post_str->push_back(' ');
			}	
		}
		//跳过空格 换行 过界,优化时间 
		//防止后续报错
		if ('\t' == str[i]) continue;
		if (' ' == str[i]) continue;
		if (i >= length) break;

		//如果是“（”直接压入栈 ：“（”优先级最低
		if ('(' == str[i]) {
			sta->push(str[i]);
		}
		//如果是 “）”
		// 则在找到 “）” 之前一直让运算符出栈 ：“）”
		//推入后缀字符串中 ：“）”不入栈
		else if (')' == str[i]) {
			char cha = sta->top();
			while (cha!='(')
			{
				sta->pop();
				if(sta->empty()) throw std::runtime_error("括号未闭合");
				post_str->push_back(cha);
				cha = sta->top();	
				
			}
			sta->pop();
		}
		//如果是优先级高的一些运算符那就
		//则在找到优先级比他低或栈为空（#）之前一直让运算符出栈  ：“（”优先级最低
		//推入后缀字符串中 
		//再将自己推入入栈
		else if ('*' == str[i] || '/'==str[i] || '%'==str[i]) {
			while (sta->size()!=0 && '+'!=sta->top() && '-'!=sta->top() && '('!=sta->top())
			{
					post_str->push_back(sta->top());
					sta->pop();
			}
			sta->push(str[i]);
		}
		//优先级低的就只有栈空（“#”） 或 “（”比他低了
		else if('+'==str[i]||'-'==str[i])
		{
			while (sta->size() != 0 && '(' != sta->top())
			{
					post_str->push_back(sta->top());
					sta->pop();
			}
			sta->push(str[i]);
		}
		else
		{
			throw std::runtime_error("异常字符");
		}
	}
	//取出最后的运算符：一般只有一个
	while (!sta->empty())
	{
		char c = sta->top();
		sta->pop();
		if ('(' == c) throw std::runtime_error("括号未闭合");
		post_str->push_back(c);
	}

	delete sta;
	return post_str;
}
 //计算后缀
static  double cal_postfix(const std::string& str) {
	 //预处理

	 //栈
	 std::stack<double>* s=new std::stack<double>();
	 //缓冲字符
	 std::string* strs=new std::string();
	 //缓冲运算数
	 double a=0, b=0;

	 //遍历字符
	 for (size_t i = 0; i < str.size(); i++)
	 {
		 //读取数字
		 while (isdigit(str[i]) || '.' == str[i])
		 {
			 //推入第一个是数的值的一部分
			 strs->push_back(str[i++]);
			 //看看下一个是否还是数的一部分
			 if (!isdigit(str[i]) && '.' != str[i]) {
				 //如果此数结束，将其转为double类型，压栈
				 s->push(atof(strs->c_str()));
				 strs->clear();
				 //检测下一个是否为数字：在转后缀方法中标记
				 //是：继续，否：跳出while
				 if (' ' == str[i]) {
					 //让i不要指向‘ ’字符
					 i++;
					 continue;
				 }
				 //防止重复操作
				 i++;
				 break;
			 }
			
		 }
		 //从后往前取数出
		 b = s->top();
		 s->pop();
		 //如果不足用0补
		 a = s->empty() ? 0 : s->top();
		 //防止推出空栈
		 if (a)s->pop();
		 //计算，压栈
		 switch (str[i])
		 {
		 case '+':
			 s->push(a + b);
			 break;
		 case '-':
			 s->push(a - b);
			 break;
		 case '*':
			 s->push(a * b);
			 break;
		 case '/':
			 s->push(a / b);
			 break;
		 }
	 }
	 //取出值
	 double val = s->top();
	 //释放内存
	 delete s;
	 delete strs;
	 return val;
 }

 int main() {
	 //测试程序
	 std::string str;
	 std::cout<<"输入运算式："<<std::endl;
	 std::cin >> str;
	 std::string* s=swich_to_postfix(str);
	 std::cout << "后缀式：" << std::endl;
	 std::cout << *s << std::endl;
	 std::cout << "结果：" << std::endl;
	 std::cout << cal_postfix(*s);
	 system("pause");
 }