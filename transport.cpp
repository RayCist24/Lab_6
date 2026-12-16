#include "transport.h"

#include <ostream>
#include <string>

Transport::Transport(const std::string& name) : name_(name) {}

const std::string& Transport::GetName() const { return name_; }

void Transport::PrintName(std::ostream& os) const {
	os << "Название: " << name_ << "\n";
}