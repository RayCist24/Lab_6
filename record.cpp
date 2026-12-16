#include "record.h"

#include <ostream>
#include <string>

Record::Record(int id, const std::string& name) : id_(id), name_(name) {}

int Record::GetId() const { return id_; }

const std::string& Record::GetName() const { return name_; }

bool Record::operator==(const Record& other) const {
	return id_ == other.id_;
}

bool Record::operator<(const Record& other) const {
	return id_ < other.id_;
}

std::ostream& operator<<(std::ostream& os, const Record& record) {
	os << record.GetId() << ":" << record.GetName();
	return os;
}