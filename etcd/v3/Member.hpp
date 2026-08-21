#ifndef __V3_ETCDV3MEMBERS_HPP__
#define __V3_ETCDV3MEMBERS_HPP__

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace etcdv3 {
class Member {
 public:
  Member();

  void set_id(uint64_t const& id);
  uint64_t const& get_id() const;
  void set_name(const char* name);
  const char* get_name() const;
  void add_peer_url(const char* peer_url);
  std::size_t peer_urls_size() const;
  const char* peer_url(std::size_t index) const;
  void add_client_url(const char* client_url);
  std::size_t client_urls_size() const;
  const char* client_url(std::size_t index) const;
  void set_learner(bool isLearner);
  bool get_learner() const;

 private:
  uint64_t id;
  std::string name;
  std::vector<std::string> peerURLs;
  std::vector<std::string> clientURLs;
  bool isLearner;
};
}  // namespace etcdv3
#endif
