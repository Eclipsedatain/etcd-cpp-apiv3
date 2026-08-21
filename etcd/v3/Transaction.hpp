#ifndef V3_SRC_TRANSACTION_HPP_
#define V3_SRC_TRANSACTION_HPP_

#include <memory>

namespace etcdserverpb {
class TxnRequest;
}

namespace etcdv3 {

enum class CompareResult {
  EQUAL = 0,
  GREATER = 1,
  LESS = 2,
  NOT_EQUAL = 3,
};

enum class CompareTarget {
  VERSION = 0,
  CREATE = 1,
  MOD = 2,
  VALUE = 3,
  LEASE = 4,
};

class Transaction {
 public:
  Transaction();
  ~Transaction();

  union Value {
    int64_t version;
    int64_t create_revision;
    int64_t mod_revision;
    const char* value;
    int64_t lease;
  };

  void add_compare(const char* key, CompareTarget const& target,
                   CompareResult const& result, Value const& target_value,
                   const char* range_end = "");

  void add_compare_version(const char* key, int64_t const& version,
                           const char* range_end = "");
  void add_compare_version(const char* key, CompareResult const& result,
                           int64_t const& version, const char* range_end = "");
  void add_compare_create(const char* key, int64_t const& create_revision,
                          const char* range_end = "");
  void add_compare_create(const char* key, CompareResult const& result,
                          int64_t const& create_revision,
                          const char* range_end = "");
  void add_compare_mod(const char* key, int64_t const& mod_revision,
                       const char* range_end = "");
  void add_compare_mod(const char* key, CompareResult const& result,
                       int64_t const& mod_revision, const char* range_end = "");
  void add_compare_value(const char* key, const char* value,
                         const char* range_end = "");
  void add_compare_value(const char* key, CompareResult const& result,
                         const char* value, const char* range_end = "");
  void add_compare_lease(const char* key, int64_t const& lease,
                         const char* range_end = "");
  void add_compare_lease(const char* key, CompareResult const& result,
                         int64_t const& lease, const char* range_end = "");

  void add_success_range(const char* key, const char* range_end = "",
                         bool const recursive = false, const int64_t limit = 0);
  void add_success_put(const char* key, const char* value,
                       int64_t const leaseid = 0, const bool prev_kv = false);
  void add_success_delete(const char* key, const char* range_end = "",
                          bool const recursive = false,
                          const bool prev_kv = false);
  void add_success_txn(const std::shared_ptr<Transaction> txn);

  void add_failure_range(const char* key, const char* range_end = "",
                         bool const recursive = false, const int64_t limit = 0);
  void add_failure_put(const char* key, const char* value,
                       int64_t const leaseid = 0, const bool prev_kv = false);
  void add_failure_delete(const char* key, const char* range_end = "",
                          bool const recursive = false,
                          const bool prev_kv = false);
  void add_failure_txn(const std::shared_ptr<Transaction> txn);

  /**
   * @brief Compare, and create if succeed. If failed, the response will
   *        contains the previous value in "values()" field.
   */
  void setup_compare_and_create(const char* key, const char* prev_value,
                                const char* create_key, const char* value,
                                int64_t const leaseid = 0);

  /**
   * @brief Compare, or create if failed. If failed, the response will contains
   *        the previous value in "values()" field.
   */
  void setup_compare_or_create(const char* key, const char* prev_value,
                               const char* create_key, const char* value,
                               int64_t const leaseid = 0);

  /**
   * @brief Compare, and swap if succeed. If failed, the response will contains
   *        the previous value in "values()" field.
   */
  void setup_compare_and_swap(const char* key, const char* prev_value,
                              const char* value, int64_t const leaseid = 0);

  /**
   * @brief Compare, and swap if failed. If failed, the response will contains
   *        the previous value in "values()" field.
   */
  void setup_compare_or_swap(const char* key, const char* prev_value,
                             const char* value, int64_t const leaseid = 0);

  /**
   * @brief Compare, and delete if succeed. If failed, the response will
   *        contains the previous value in "values()" field.
   */
  void setup_compare_and_delete(const char* key, const char* prev_value,
                                const char* delete_key,
                                const char* range_end = "",
                                const bool recursive = false);

  /**
   * @brief Compare, or delete if failed. If failed, the response will contains
   * the previous value in "values()" field.
   */
  void setup_compare_or_delete(const char* key, const char* prev_value,
                               const char* delete_key,
                               const char* range_end = "",
                               const bool recursive = false);

  /**
   * @brief Compare, and create if succeed. If failed, the response will
   *        contains the previous value in "values()" field.
   */
  void setup_compare_and_create(const char* key, const int64_t prev_revision,
                                const char* create_key, const char* value,
                                int64_t const leaseid = 0);

  /**
   * @brief Compare, or create if failed. If failed, the response will contains
   *        the previous value in "values()" field.
   */
  void setup_compare_or_create(const char* key, const int64_t prev_revision,
                               const char* create_key, const char* value,
                               int64_t const leaseid = 0);

  /**
   * @brief Compare, and swap if succeed. If failed, the response will contains
   *        the previous value in "values()" field.
   */
  void setup_compare_and_swap(const char* key, const int64_t prev_revision,
                              const char* value, int64_t const leaseid = 0);

  /**
   * @brief Compare, and swap if failed. If failed, the response will contains
   *        the previous value in "values()" field.
   */
  void setup_compare_or_swap(const char* key, const int64_t prev_revision,
                             const char* value, int64_t const leaseid = 0);

  /**
   * @brief Compare, and delete if succeed. If failed, the response will
   *        contains the previous value in "values()" field.
   */
  void setup_compare_and_delete(const char* key, const int64_t prev_revision,
                                const char* delete_key,
                                const char* range_end = "",
                                const bool recursive = false);

  /**
   * @brief Compare, or delete if failed. If failed, the response will contains
   * the previous value in "values()" field.
   */
  void setup_compare_or_delete(const char* key, const int64_t prev_revision,
                               const char* delete_key,
                               const char* range_end = "",
                               const bool recursive = false);

  // Keep for backwards compatibility.

  // update without `get` and no `prev_kv` returned
  void setup_put(const char* key, const char* value);
  void setup_delete(const char* key);
  void setup_delete(const char* key, const char* range_end,
                    const bool recursive = false);

  std::shared_ptr<etcdserverpb::TxnRequest> txn_request;
};

}  // namespace etcdv3

#endif
