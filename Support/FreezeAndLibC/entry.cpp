
/* This project exists to show exactly how the default compiler settings will 
build freeze*/
#include "../Freeze/FreezeMain.cpp"

extern void _cdecl StartUpPoint();
int main(int argc, char* argv)
{
	StartUpPoint();
	return 0;
}