#include "main.hpp"

int main()
{
	if (!application::Initialize())
	{
		return -1;
	}

	application::Run();

	return 0;
}