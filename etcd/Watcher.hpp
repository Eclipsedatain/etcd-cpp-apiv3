#ifndef __ETCD_WATCHER_HPP__
#define __ETCD_WATCHER_HPP__

#include <atomic>
#include <functional>
#include <string>
#include <thread>

#include "etcd/Response.hpp"

namespace etcd {
// forward declaration to avoid header/library dependency
class Client;

class Watcher {
 public:
  Watcher(Client const& client, const char* key,
          std::function<void(Response)> callback, bool recursive = false);
  Watcher(SyncClient const& client, const char* key,
          std::function<void(Response)> callback, bool recursive = false);
  Watcher(Client const& client, const char* key, const char* range_end,
          std::function<void(Response)> callback);
  Watcher(SyncClient const& client, const char* key, const char* range_end,
          std::function<void(Response)> callback);
  Watcher(Client const& client, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback, bool recursive = false);
  Watcher(SyncClient const& client, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback, bool recursive = false);
  Watcher(Client const& client, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback);
  Watcher(SyncClient const& client, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback);
  Watcher(const char* address, const char* key,
          std::function<void(Response)> callback, bool recursive = false);
  Watcher(const char* address, const char* key, const char* range_end,
          std::function<void(Response)> callback);
  Watcher(const char* address, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback, bool recursive = false);
  Watcher(const char* address, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, std::function<void(Response)> callback,
          bool recursive = false, int const auth_token_ttl = 300);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, const char* range_end,
          std::function<void(Response)> callback,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, int64_t fromIndex,
          std::function<void(Response)> callback, bool recursive = false,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, const char* range_end, int64_t fromIndex,
          std::function<void(Response)> callback,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* ca, const char* cert,
          const char* privkey, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback, bool recursive = false,
          const char* target_name_override = "");
  Watcher(const char* address, const char* ca, const char* cert,
          const char* privkey, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback,
          const char* target_name_override = "");

  Watcher(Client const& client, const char* key,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false);
  Watcher(SyncClient const& client, const char* key,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false);
  Watcher(Client const& client, const char* key, const char* range_end,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback);
  Watcher(SyncClient const& client, const char* key, const char* range_end,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback);
  Watcher(Client const& client, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false);
  Watcher(SyncClient const& client, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false);
  Watcher(Client const& client, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback);
  Watcher(SyncClient const& client, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback);
  Watcher(const char* address, const char* key,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false);
  Watcher(const char* address, const char* key, const char* range_end,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback);
  Watcher(const char* address, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false);
  Watcher(const char* address, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, const char* range_end,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, int64_t fromIndex,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* username, const char* password,
          const char* key, const char* range_end, int64_t fromIndex,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback,
          int const auth_token_ttl = 300);
  Watcher(const char* address, const char* ca, const char* cert,
          const char* privkey, const char* key, int64_t fromIndex,
          std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback, bool recursive = false,
          const char* target_name_override = "");
  Watcher(const char* address, const char* ca, const char* cert,
          const char* privkey, const char* key, const char* range_end,
          int64_t fromIndex, std::function<void(Response)> callback,
          std::function<void(bool)> wait_callback,
          const char* target_name_override = "");

  Watcher(Watcher const&) = delete;
  Watcher(Watcher&&) = delete;

  /**
   * Wait util the task has been stopped, actively or passively, e.g., the
   * watcher get cancelled or the server closes the connection.
   *
   * Returns true if the watcher is been normally cancelled, otherwise false.
   */
  bool Wait();

  /**
   * An async wait, the callback will be called when the task has been stopped.
   *
   * The callback parameter would be true if the watch is been normally
   * cancelled.
   *
   * Note that you shouldn't use the watcher itself inside the `Wait()` callback
   * as the callback will be invoked in a separate **detached** thread where the
   * watcher may have been destroyed.
   *
   * @return true if the callback has been set successfully (no existing
   * callback).
   */
  bool Wait(std::function<void(bool)> callback);

  /**
   * Stop the watching action.
   */
  bool Cancel();

  /**
   * Whether the watcher has been cancelled.
   */
  bool Cancelled() const;

  ~Watcher();

 protected:
  void doWatch(std::string const& key, std::string const& range_end,
               std::string const& auth_token,
               std::function<void(Response)> callback);

  std::function<void(Response)> callback;
  std::function<void(bool)> wait_callback;

  // Don't use `pplx::task` to avoid sharing thread pool with other actions on
  // the client to avoid any potential blocking, which may block the keepalive
  // loop and evict the lease.
  std::thread task_;

  struct EtcdServerStubs;
  struct EtcdServerStubsDeleter {
    void operator()(etcd::Watcher::EtcdServerStubs* stubs);
  };
  std::unique_ptr<EtcdServerStubs, EtcdServerStubsDeleter> stubs;

 private:
  int64_t fromIndex;
  bool recursive;
  std::atomic_bool cancelled;
};
}  // namespace etcd

#endif
