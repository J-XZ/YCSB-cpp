//
//  trace_db.h
//  YCSB-cpp
//
//  CXLKV trace-file generator DB binding.
//

#ifndef YCSB_C_TRACE_DB_H_
#define YCSB_C_TRACE_DB_H_

#include <atomic>
#include <fstream>
#include <string>
#include <vector>

#include "core/db.h"

namespace ycsbc {

class TraceDB : public DB {
 public:
  TraceDB();

  void Init() override;
  void Cleanup() override;

  Status Read(const std::string &table, const std::string &key,
              const std::vector<std::string> *fields,
              std::vector<Field> &result) override;

  Status Scan(const std::string &table, const std::string &key,
              int record_count, const std::vector<std::string> *fields,
              std::vector<std::vector<Field>> &result) override;

  Status Update(const std::string &table, const std::string &key,
                std::vector<Field> &values) override;

  Status Insert(const std::string &table, const std::string &key,
                std::vector<Field> &values) override;

  Status Delete(const std::string &table, const std::string &key) override;

 private:
  static std::atomic<int> next_worker_;

  void WriteRecord(const char *op, const std::string &key, uint64_t len);
  uint64_t ValueBytes(const std::vector<Field> &values) const;

  std::ofstream out_;
  int trace_no_ = -1;
  bool flush_each_op_ = false;
  bool update_reads_before_write_ = false;
};

DB *NewTraceDB();

}  // namespace ycsbc

#endif  // YCSB_C_TRACE_DB_H_
