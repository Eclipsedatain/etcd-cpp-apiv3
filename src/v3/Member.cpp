#include "etcd/v3/Member.hpp"

etcdv3::Member::Member() {
  id = 0;
  name = "";
  peerURLs = {};
  clientURLs = {};
  isLearner = false;
}

void etcdv3::Member::set_id(uint64_t const& id) { this->id = id; }

void etcdv3::Member::set_name(const char* name) { this->name = name; }

void etcdv3::Member::add_peer_url(const char* peer_url) {
  this->peerURLs.emplace_back(peer_url);
}

std::size_t etcdv3::Member::peer_urls_size() const { return peerURLs.size(); }

const char* etcdv3::Member::peer_url(std::size_t index) const {
  return peerURLs[index].c_str();
}

void etcdv3::Member::add_client_url(const char* client_url) {
  this->clientURLs.emplace_back(client_url);
}

std::size_t etcdv3::Member::client_urls_size() const {
  return clientURLs.size();
}

const char* etcdv3::Member::client_url(std::size_t index) const {
  return clientURLs[index].c_str();
}

void etcdv3::Member::set_learner(bool isLearner) {
  this->isLearner = isLearner;
}

uint64_t const& etcdv3::Member::get_id() const { return id; }

const char* etcdv3::Member::get_name() const { return name.c_str(); }

bool etcdv3::Member::get_learner() const { return isLearner; }
