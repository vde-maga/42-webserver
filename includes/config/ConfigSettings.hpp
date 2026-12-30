#ifndef CONFIGSETTINGS_HPP
#define CONFIGSETTINGS_HPP

#include "config/ConfigTokens.hpp"
#include "config/ServerConfig.hpp"

void applySetting(const Directive &directive, Location &location);
void applyRedirect(const Directive &directive, Location &location);
void resolvePaths(const std::string &prefix, Location &location);
ListenAddress parseListen(const Directive &directive);

#endif
