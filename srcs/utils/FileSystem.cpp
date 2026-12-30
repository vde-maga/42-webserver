#include "utils/FileSystem.hpp"

#include "utils/Text.hpp"

#include <stdexcept>

#include <dirent.h>
#include <sys/stat.h>

static bool sameFile(const struct stat &left, const struct stat &right)
{
	return left.st_dev == right.st_dev && left.st_ino == right.st_ino;
}

static void failWorkingDirectory()
{
	throw std::runtime_error("cannot read the working directory");
}

/* The name the folder "wanted" has inside its parent "directory". */
static std::string nameInside(const std::string &directory, const struct stat &wanted)
{
	DIR *handle = opendir(directory.c_str());
	struct dirent *entry;
	std::string name;

	if (handle == NULL)
		failWorkingDirectory();
	while ((entry = readdir(handle)) != NULL)
	{
		struct stat info;

		if (name.empty() && stat((directory + "/" + entry->d_name).c_str(), &info) == 0 &&
			sameFile(info, wanted))
			name = entry->d_name;
	}
	closedir(handle);
	if (name.empty())
		failWorkingDirectory();
	return name;
}

bool fileExists(const std::string &path)
{
	struct stat info;

	return stat(path.c_str(), &info) == 0;
}

bool isDirectory(const std::string &path)
{
	struct stat info;

	return stat(path.c_str(), &info) == 0 && S_ISDIR(info.st_mode);
}

bool isRegularFile(const std::string &path)
{
	struct stat info;

	return stat(path.c_str(), &info) == 0 && S_ISREG(info.st_mode);
}

std::string joinPath(const std::string &directory, const std::string &name)
{
	const bool directoryEnds = endsWith(directory, "/");
	const bool nameStarts = startsWith(name, "/");

	if (name.empty())
		return directory;
	if (directoryEnds && nameStarts)
		return directory + name.substr(1);
	if (directoryEnds || nameStarts)
		return directory + name;
	return directory + "/" + name;
}

std::string fullName(const std::string &prefix, const std::string &name)
{
	if (!name.empty() && name[0] == '/')
		return name;
	return prefix + name;
}

std::string directoryOf(const std::string &path)
{
	const std::size_t slash = path.rfind('/');

	if (slash == std::string::npos)
		return ".";
	if (slash == 0)
		return "/";
	return path.substr(0, slash);
}

std::string fileNameOf(const std::string &path)
{
	return path.substr(path.rfind('/') + 1);
}

std::string extensionOf(const std::string &path)
{
	const std::string name = fileNameOf(path);
	const std::size_t dot = name.rfind('.');

	if (dot == std::string::npos || dot == 0)
		return "";
	return toLower(name.substr(dot));
}

/* The same string getcwd() returns, with the functions the subject allows. */
std::string currentDirectory()
{
	struct stat here;
	struct stat up;
	std::string parent = "..";
	std::string name;

	if (stat(".", &here) != 0)
		failWorkingDirectory();
	while (true)
	{
		if (stat(parent.c_str(), &up) != 0)
			failWorkingDirectory();
		if (sameFile(here, up))
			break;
		name = "/" + nameInside(parent, here) + name;
		here = up;
		parent += "/..";
	}
	if (name.empty())
		return "/";
	return name;
}
