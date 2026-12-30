#include "config/ConfigParser.hpp"
#include "network/Server.hpp"
#include "utils/FileSystem.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <unistd.h>

static std::string currentDirectory()
{
	char name[4096];

	if (getcwd(name, sizeof(name)) == NULL)
		throw std::runtime_error("cannot read the working directory");
	return std::string(name);
}

static std::string absolutePrefix(const std::string &prefix)
{
	std::string absolute = prefix.empty() ? currentDirectory() : prefix;

	if (!isDirectory(absolute))
		throw std::runtime_error("'" + absolute + "' is not a directory");
	if (absolute[absolute.size() - 1] != '/')
		absolute += "/";
	return absolute;
}

static int usage(const char *program)
{
	std::cerr << "usage: " << program << " [-p prefix] [configuration file]" << std::endl;
	return 2;
}

int main(int argc, char **argv)
{
	std::string prefix;
	std::string configFile = "configs/default.conf";
	bool hasConfigFile = false;

	for (int i = 1; i < argc; ++i)
	{
		const std::string argument = argv[i];

		if (argument == "-p")
		{
			if (i + 1 >= argc || argv[i + 1][0] == '-' || argv[i + 1][0] == '\0')
				return usage(argv[0]);
			prefix = argv[++i];
		}
		else if (argument.size() > 2 && argument.compare(0, 2, "-p") == 0)
			prefix = argument.substr(2);
		else if (!argument.empty() && argument[0] == '-')
			return usage(argv[0]);
		else if (hasConfigFile)
			return usage(argv[0]);
		else
		{
			configFile = argument;
			hasConfigFile = true;
		}
	}
	try
	{
		const std::string root = absolutePrefix(prefix);
		const std::vector<ServerConfig> configs = loadConfigFile(fullName(root, configFile), root);
		Server server(configs);

		server.openListeningSockets();
		server.run();
	}
	catch (const std::exception &error)
	{
		std::cerr << "webserv: " << error.what() << std::endl;
		return 1;
	}
	return 0;
}
