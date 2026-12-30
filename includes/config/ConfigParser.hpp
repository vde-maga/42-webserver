#ifndef CONFIGPARSER_HPP
#define CONFIGPARSER_HPP

#include "config/ConfigTokens.hpp"
#include "config/ServerConfig.hpp"

#include <set>
#include <string>
#include <vector>

class ConfigParser
{
public:
	ConfigParser(const std::string &text, const std::string &fileName, const std::string &prefix);

	std::vector<ServerConfig> parse();

private:
	std::vector<ServerConfig> parseServers();
	ServerConfig parseServer();
	void parseLocations(const std::vector<std::size_t> &starts, ServerConfig &server);
	Location parseLocation(const ServerConfig &server);
	std::string parseLocationPath(const ServerConfig &server);
	void addListenAddress(const Directive &directive, ServerConfig &server);

	const std::string _fileName;
	const std::string _prefix;
	ConfigTokens _tokens;
	std::set<std::string> _usedAddresses;
};

std::vector<ServerConfig> loadConfigFile(const std::string &fileName, const std::string &prefix);

#endif
