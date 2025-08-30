#include <iostream>
#include <string>
#include <map>
using namespace std;

struct Instruction
{
	string op;
	int arg;
};

class CPU
{
private:
	int PC = 0;
	int ACC = 0;
	bool running = true;
	map<int, Instruction> RAM;
public:
	CPU(const map<int, Instruction>& program) : RAM(program) {}
	Instruction fetch()
	{
		if(RAM.find(PC) == RAM.end())
		{
			cout<<"No instruction at address "<<PC<<endl;
			running = false;
			return {"HLT", 0};
		}
		return RAM[PC];
	}
	void decodeExecute(const Instruction& inst)
	{	
		cout<<"PC="<<PC<<" ACC="<<ACC<<" Executing: "<<inst.op<<" "<<inst.arg<<endl;
		if(inst.op == "LDA") ACC = RAM[inst.arg].arg;
		else if(inst.op == "STA") RAM[inst.arg].arg = ACC;
		else if(inst.op == "ADD") ACC += RAM[inst.arg].arg;
		else if(inst.op == "SUB") ACC -= RAM[inst.arg].arg;
		else if(inst.op == "BRA")
		{
			PC = inst.arg;
			return;
		}
		else if(inst.op == "BRZ")
		{
			if(ACC == 0)
			{
				PC = inst.arg;
				return;
			}
		}
		else if(inst.op == "HLT") running = false;
		else
		{
			cout<<"Unknow instruction: "<<inst.op<<endl;
			running = false;
		}
		PC++;	
	}
	void run()
	{
		while(running)
		{
			Instruction inst = fetch();
			decodeExecute(inst);
		}
	}
	void dumpRAM(int from=0, int to=80)
	{
		cout<<"\n--- RAM dump ---\n";
		for(int i=from; i<=to; i++)
		{
			if(RAM.find(i) != RAM.end())
			{
				cout<<i<<": "<<RAM[i].op<<" "<<RAM[i].arg<<endl;
			}
		}
	}
};

int main()
{
	map<int, Instruction> program;
	program[0] = {"LDA", 80};
	program[1] = {"SUB", 10};
	program[2] = {"STA", 80};
	program[3] = {"BRZ", 5};
	program[4] = {"BRA", 0};
	program[5] = {"HLT", 0};
	program[10] = {"DAT", 1000};
	program[80] = {"DAT", 5000};
	CPU cpu(program);
	cpu.run();
	cpu.dumpRAM(0, 80);
	return 0;
}
