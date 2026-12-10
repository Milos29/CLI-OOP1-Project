#ifndef Pipe_h
#define Pipe_h


#include <string>


class Pipe
{
public:
	Pipe();
	void setPipeIO(const std::string& input);
	std::string getPipeIO() const;

private:
	std::string pipe;
};


#endif // Pipe_h
