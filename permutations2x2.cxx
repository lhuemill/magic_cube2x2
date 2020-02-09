// ./permutations2x2.cxx
//
// Generate list of all Magic Cube 2x2 Permutations
//
// Copyright 2019 Louis Huemiller
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    http://www.apache.org/licenses/LICENSE-2.0
//
//    Unless required by applicable law or agreed to in writing, software
//    distributed under the License is distributed on an "AS IS" BASIS,
//    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//    See the License for the specific language governing permissions and
//    limitations under the License.

#include <assert.h>
#include <climits>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <unistd.h>
#include <unordered_map>

#include <sys/time.h>
#include <sys/times.h>

#include <getopt.h>

#include "magic_cube2x2.h"

using namespace std;

#define TS_DIFF2DOUBLE(a, b) \
	(((double) ((b)->tv_sec - (a)->tv_sec)) \
	+ (((double)((b)->tv_nsec - (a)->tv_nsec)) / 1.0e9) )

void print_stats(bool always_display=false);

class DictStat {
	public:
		void reset_per_interval_stats() {
			contains_num = 0;
			contains_total_time = 0.0;
			contains_max_time = 0.0;
			get_num = 0;
			get_total_time = 0.0;
			get_max_time = 0.0;
			set_num = 0;
			set_total_time = 0.0;
			set_max_time = 0.0;
		}

		// TODO: Create and use as return value a structure instead of a map.
		//       Current implementation has issue in that _num values are
		//       returned as map values of type double, but they should be
		//       of type unsinged long.
		map<string, double> stats() {
			map<string, double> rv;

			rv["contains_num"] = contains_num;
			rv["contains_avg_time"] = (contains_num)
				? contains_total_time / contains_num : 3.0;
			rv["contains_max_time"] = contains_max_time;
			rv["get_num"] = get_num;
			rv["get_avg_time"] = (get_num)
				? get_total_time / get_num : 0.0;
			rv["get_max_time"] = get_max_time;
			rv["set_num"] = set_num;
			rv["set_avg_time"] = (set_num)
				? set_total_time / set_num : 0.0;
			rv["set_max_time"] = set_max_time;

			// Reset per-interval stats.
			reset_per_interval_stats();

			return rv;
		}

		// TODO: Create and use as return value a structure instead of a map.
		//       Current implementation has issue in that _num values are
		//       returned as map values of type double, but they should be
		map<string, double> stats_overall() {
			map<string, double> rv;

			rv["contains_num"] = overall_contains_num;
			rv["contains_avg_time"] = (overall_contains_num)
				? overall_contains_total_time / overall_contains_num : 0.0;
			rv["contains_max_time"] = overall_contains_max_time;
			rv["get_num"] = overall_get_num;
			rv["get_avg_time"] = (overall_get_num)
				? overall_get_total_time / overall_get_num : 0.0;
			rv["get_max_time"] = overall_get_max_time;
			rv["set_num"] = overall_set_num;
			rv["set_avg_time"] = (overall_set_num)
				? overall_set_total_time / overall_set_num : 0.0;
			rv["set_max_time"] = overall_set_max_time;

			return rv;
		}

		std::unordered_map<string, string>::iterator begin() noexcept {
			return data.begin();
		}

		std::unordered_map<string, string>::iterator end() noexcept {
			return data.end();
		}

		// TODO: Intercept iterator dereference. Accumulate its stats
		//       into get_num, get_total_time, and get_max_time.

		void insert(pair<string, string> val) {
			int rv_int;
			struct timespec start_time, end_time;
			double td;

			set_num++;
			overall_set_num++;
			rv_int = clock_gettime(CLOCK_REALTIME, &start_time);
			assert(rv_int == 0);

			(void) data.insert(val);

			rv_int = clock_gettime(CLOCK_REALTIME, &end_time);
			assert(rv_int == 0);

			td = TS_DIFF2DOUBLE(&start_time, &end_time);
			set_total_time += td;
			overall_set_total_time += td;
			if (td > set_max_time) { set_max_time = td; }
			if (td > overall_set_max_time) { overall_set_max_time = td; }
		}

		std::unordered_map<string, string>::iterator find(const string& k) {
			int rv_int;
			struct timespec start_time, end_time;
			double td;
			std::unordered_map<string, string>::iterator rv;

			contains_num++;
			overall_contains_num++;
			rv_int = clock_gettime(CLOCK_REALTIME, &start_time);
			assert(rv_int == 0);

			rv = data.find(k);

			rv_int = clock_gettime(CLOCK_REALTIME, &end_time);
			assert(rv_int == 0);

			td = TS_DIFF2DOUBLE(&start_time, &end_time);
			contains_total_time += td;
			overall_contains_total_time += td;
			if (td > get_max_time) { contains_max_time = td; }
			if (td > overall_get_max_time) { overall_contains_max_time = td; }

			return rv;
		}

		pair<std::unordered_map<string, string>::iterator, bool>
			emplace(string k, string v) {
			int rv_int;
			struct timespec start_time, end_time;
			double td;
			pair<std::unordered_map<string, string>::iterator, bool> rv;

			set_num++;
			overall_set_num++;
			rv_int = clock_gettime(CLOCK_REALTIME, &start_time);
			assert(rv_int == 0);

			rv = data.emplace(k, v);

			rv_int = clock_gettime(CLOCK_REALTIME, &end_time);
			assert(rv_int == 0);

			td = TS_DIFF2DOUBLE(&start_time, &end_time);
			set_total_time += td;
			overall_set_total_time += td;
			if (td > set_max_time) { set_max_time = td; }
			if (td > overall_set_max_time) { overall_set_max_time = td; }

			return rv;
		}

		// TODO: use size_type instead of size_t
		size_t size() const noexcept {
			return data.size();
		}

	private:
		unsigned long contains_num = 0;
		double contains_total_time = 0.0;
		double contains_max_time = 0.0;
		unsigned long get_num = 0;
		double get_total_time = 0.0;
		double get_max_time = 0.0;
		unsigned long set_num = 0;
		double set_total_time = 0.0;
		double set_max_time = 0.0;

		unsigned long overall_contains_num = 0;
		double overall_contains_total_time = 0.0;
		double overall_contains_max_time = 0.0;
		unsigned long overall_get_num = 0;
		double overall_get_total_time = 0.0;
		double overall_get_max_time = 0.0;
		unsigned long overall_set_num = 0;
		double overall_set_total_time = 0.0;
		double overall_set_max_time = 0.0;

		// TODO: Provide a command-line method of selecting which
		//       type (i.e. unordered_map, map) that is used to store
		//       the permutations.
		unordered_map<string, string> data;
		// map<string, string> data;
};

class State {
	public:
		enum States { INIT=1, GENERATE=2, REPORT=3 };
		map<States, string> nemonic_map = {
			{INIT, "INIT"},
			{GENERATE, "GEN"},
			{REPORT, "REPT"},
		};

		States state;
		struct timespec prog_start_time;
		struct timespec current_state_start_time;
		struct timespec prev_stat_time;
		unsigned int depth;
		bool gen_stats_heading_displayed;
		bool rept_stats_heading_displayed;
		deque<pair<string, string> > leaves;
		deque<pair<string, string> > leaves_next;
		unsigned int permutations_reported;

		// TODO: Provide a command-line method of selecting which
		//       type (i.e. unordered_map, map) that is used to store
		//       the permutations.
		// unordered_map<string, string> permutations;
		// map<string, string> permutations;
		DictStat permutations;

		State() {
			int rv = clock_gettime(CLOCK_REALTIME, &this->prog_start_time);
			assert(rv == 0);
			set(State::States::INIT);
			depth = UINT_MAX;
			gen_stats_heading_displayed = false;
			rept_stats_heading_displayed = false;
			permutations_reported = 0;
		}

		void set(States state) {
			this->state = state;
			int rv = clock_gettime(CLOCK_REALTIME, &this->current_state_start_time);
			assert(rv == 0);

			// Clear previous stat time, each time the state is changed.
			prev_stat_time = {};
		}

		string nemonic(States state) {
			return nemonic_map[state];
		}
};
State state;

class MemStats {
	public:
		MemStats() {
			pagesize = sysconf(_SC_PAGESIZE);
			assert(pagesize >= 1);

			f_statm.open("/proc/self/statm");
		}

	map<string, size_t> stats() {
		map<string, size_t> rv;
		size_t vm_size;
		size_t resident;
		size_t resident_shared;
		size_t text;
		size_t data_stack;
		
		f_statm.seekg(0, ios_base::beg);
		f_statm >> vm_size >> resident >> resident_shared >> text >> data_stack;
		rv["vm_size"] = vm_size * pagesize;
		rv["resident"] = resident * pagesize;
		rv["resident_shared"] = resident_shared * pagesize;
		rv["text"] = text * pagesize;
		rv["data_stack"] = data_stack * pagesize;

		return rv;
	}

	size_t pagesize;
	ifstream f_statm;
};

MemStats mem_stats;
size_t ticks_per_sec;

#ifndef _GNU_SOURCE
#define _GNU_SOURCE /* for program_invocation_short_name */
#endif

static void usage(void);
static void help(void);

static void usage(void)
{
	cout << "usage: " << program_invocation_short_name << ' '
		<< "[-h?] [(-n|--max_depth) max_depth] [--results_suppress]" << endl;
}

static void help(void)
{
	usage();
	puts("Magic Cube 2x2 Permutations");
	puts("  -n,--max_depth Maximum depth");
	puts("  --results_suppress");
	puts("  -?h,--help Help");
}

#include <unistd.h>

int main(int argc, char *argv[])
{
	try {
		struct timespec current_time;
		int rv;

    // Command line parsing
    static const struct option options[] = {
			{"max_depth", required_argument, NULL, 'n'},
			{"results_suppress", no_argument},
			{} // End-of-Array Marker
		};
		char opt;
		int option_index;
		bool error;
		unsigned long arg_max_depth = LONG_MAX;
		bool arg_results_suppress = false;
		while ((opt = getopt_long(argc, argv, "n:h?", options, &option_index))
			!= EOF) {
			string option_name = options[option_index].name;
			switch (opt) {
			case 0:
				if (option_name == "results_suppress") {
					arg_results_suppress = true;
				} else {
					cerr << "Unexpected option_name of: " << option_name << endl;
					exit(23);
				}
				break;

			case 'n': {
				long val;
				char *endptr;
				val = strtol(optarg, &endptr, 10);
				if ((endptr == optarg) || (*endptr != '\0') || (val <= 0)) {
					cerr << "Invalid -n/--max_depth value of: " << optarg << endl;
					exit(20);
				}
				arg_max_depth = val;
				break;
			}

			case 'h':
			case '?':
			default:
				error = ((optopt != 0) && (optopt != '?') && (optopt != 'h'));
				if (error)
					usage();
				else
					help();
				exit(21);
			}
		}
		if (optind != argc) {
			cerr << "Unexpected positional command-line arguments" << endl;
			exit(22);
		}
		cout << "# max_depth: ";
		if (arg_max_depth != LONG_MAX) {
			cout << arg_max_depth <<  endl;
		} else {
			cout << "Unlimited" << endl;
		}
		cout << "# results_suppress: "
			<< ((arg_results_suppress) ? "True" : "False") << endl;
		rv = clock_gettime(CLOCK_REALTIME, &current_time);
		assert(rv == 0);
		cout << "# start_time: " << fixed << ((double) current_time.tv_sec
			+ ((double) current_time.tv_nsec / 1.0e9)) << endl;

		cout << "# Page_size: " << mem_stats.pagesize << endl;
		cout << "# CLOCKS_PER_SEC: " << CLOCKS_PER_SEC << endl;
		ticks_per_sec = sysconf(_SC_CLK_TCK);
		assert(ticks_per_sec >= 1);
		cout << "# ticks_per_sec: " << ticks_per_sec << endl;

		string sequence("");
		pair<string, string> entry(MagicCube2x2::solved, sequence);
		state.permutations.insert(entry);
		state.leaves_next.push_back(entry);

		state.set(State::States::GENERATE);
    for (state.depth = 1;
			(arg_max_depth == LONG_MAX) || (state.depth <= arg_max_depth);
			state.depth++) {
			if (!state.leaves_next.size()) break;

			state.leaves.clear();
			swap(state.leaves, state.leaves_next);

			print_stats(true);

			while (state.leaves.size()) {
				auto leaf = state.leaves.back();
				state.leaves.pop_back();

				MagicCube2x2 cube(leaf.first);

    		// For face in MagicCube2x2::faces:
				for (auto&& face: MagicCube2x2::faces) {
					MagicCube2x2 child(leaf.first);

    			// for direction in ["", "2", "\'"]:
					string directions[] = {"", "2", "\'"};
					for (string direction: directions) {
    				// child.rotate(face)
						child.rotate(face);

    				// if child.__str__() not in permutations:
						if (state.permutations.find(child.str())
							== state.permutations.end()) {
							string sequence = leaf.second + face + direction;
							state.permutations.emplace(child.str(), sequence);

    					state.leaves_next.push_back(pair<string, string>(child.str(),
								sequence));
						}
						print_stats();
					}
    			print_stats();
				}
				print_stats();
    	}
    }

		print_stats(true);
		cout << "# num_permutations: " << state.permutations.size() << endl;

		state.set(State::States::REPORT);
		print_stats(true);

    // for key, value in permutations.items():
		for (auto entry: state.permutations) {
			if (!arg_results_suppress) {
				cout << entry.first << " " << entry.second << endl;
			}
			state.permutations_reported++;
			print_stats();
		}
		print_stats(true);

		rv = clock_gettime(CLOCK_REALTIME, &current_time);
		assert(rv == 0);
		cout << "# Wall_Time: " << setprecision(2)
			<< TS_DIFF2DOUBLE(&state.prog_start_time, &current_time) << endl;

		struct tms resource_times;
		clock_t times_rv;
		times_rv = times(&resource_times);
		assert(times_rv != -1);
		cout << "# User_Time: " << setprecision(2)
			<< double(resource_times.tms_utime) / ticks_per_sec << endl;
		cout << "# Sys_Time: " << setprecision(2)
			<< double(resource_times.tms_stime) / ticks_per_sec << endl;

		map<string, double> stats_dict;
		stats_dict = state.permutations.stats_overall();
		cout << "# Stats:" << endl;
		for (auto entry: stats_dict) {
			// TODO: Dispaly _num values at integer instead of float.
			cout << "#   " << entry.first << ": "
				<< scientific
				<< setprecision(-1)
				<< entry.second
				<< endl;
		}

	} catch (const std::exception& ex) {
		cerr << "Unexpected Standard Exception" << endl;
		cerr << ex.what() << endl;
		exit(1);
	} catch (...) {
		cerr << "Unexpected Exception Type" << endl;
		exit(2);
	}

	return 0;
}

void print_stats(bool always_display) {
	int rv;
	double td_state_start; // Time Difference since start of current state.
	double td_prev_stat; // Time Difference since previous stat
	struct tms resource_times;
	clock_t times_rv;

	static bool gen_stats_heading_displayed = false;
	static bool rept_stats_heading_displayed = false;
	map<string, size_t> stats_mem;
	map<string, double> stats_dict;

	struct timespec current_time;
	rv = clock_gettime(CLOCK_REALTIME, &current_time);
	assert(rv == 0);

	td_state_start = ((state.current_state_start_time.tv_sec != 0)
    || (state.current_state_start_time.tv_nsec != 0))
		? TS_DIFF2DOUBLE(&state.current_state_start_time, &current_time) : 0;
	td_prev_stat = ((state.prev_stat_time.tv_sec != 0)
    || (state.prev_stat_time.tv_nsec != 0))
		? TS_DIFF2DOUBLE(&state.prev_stat_time, &current_time) : 0;

  // Display stats if any of the following are true:
  //   + always_display argument is true
  //   + In current state less then 10 seconds and its been longer
  //     then 0.1 seconds since stats were previously displayed
  //   + In current state less then 100 seconds and its been longer
  //     then 1.0 seconds since stats were previously displayed
  //   + In current state less then 1000 seconds and its been longer
  //     then 10.0 seconds since stats were previously displayed
  //   + Stats have not been display for >= 1 minute
	if (always_display
		|| ((state.prev_stat_time.tv_sec == 0)
			&& (state.prev_stat_time.tv_nsec == 0))
		|| ((td_state_start <= 10.0) && (td_prev_stat >= 0.1))
		|| ((td_state_start <= 100.0) && (td_prev_stat >= 1.0))
		|| ((td_state_start <= 1000.0) && (td_prev_stat >= 10.0))
		|| (td_prev_stat >= 60.0)) {
		double td_start; // Time Difference since start of program
		td_start = TS_DIFF2DOUBLE(&state.prog_start_time, &current_time);
			
		switch (state.state) {
		case State::GENERATE:
			times_rv = times(&resource_times);
			assert(times_rv != -1);

			if (!state.gen_stats_heading_displayed) {
			  cout << "#  "
					<< string(15, ' ') << "Time" << string(14, ' ')
					<< " |" << string(83, ' ')
					<< " |          Contains           "
					<< " |            Set" << endl;
				cout << "#         Wall,       Usr,       Sys"
					<< " | State, Permutations, Depth,"
        	<< "       Leaves,  Leaves_next,       VmSize,"
        	<< "     Resident"
        	<< " |      num,      avg,      max"
        	<< " |      num,      avg,      max" << endl;

				state.gen_stats_heading_displayed = true;
			}
			stats_mem = mem_stats.stats();
			cout << fixed
				<< "# " << setw(12) << setprecision(2) << td_start << ", "
				<< setw(9) << setprecision(2)
					<< double(resource_times.tms_utime) / ticks_per_sec << ", "
				<< setw(9) << setprecision(2)
					<< double(resource_times.tms_stime) / ticks_per_sec;

			cout << " | "
				<< setw(5) << state.nemonic(state.state).c_str() << ", "
				<< setw(12) << state.permutations.size() << ", "
				<< setw(5) << state.depth << ", "
				<< setw(12) << state.leaves.size() << ", "
				<< setw(12) << state.leaves_next.size() << ", "
				<< setw(12) << stats_mem["vm_size"] << ", "
				<< setw(12) << stats_mem["resident"];

			stats_dict = state.permutations.stats();
			cout << " | "
				<< fixed
				<< setw(8) << (unsigned long) stats_dict["contains_num"] << ", "
				// TODO: When _num is 0 print - instead of avg and max time.
				<< scientific
				<< setw(8) << setprecision(2) << stats_dict["contains_avg_time"] << ", "
				<< setw(8) << setprecision(2) << stats_dict["contains_max_time"];

			cout << " | "
				<< fixed
				<< setw(8) << (unsigned long) stats_dict["set_num"] << ", "
				// TODO: When _num is 0 print - instead of avg and max time.
				<< scientific
				<< setw(8) << setprecision(2) << stats_dict["set_avg_time"] << ", "
				<< setw(8) << setprecision(2) << stats_dict["set_max_time"]
				<< endl;

			break;
		case State::REPORT:
			times_rv = times(&resource_times);
			assert(times_rv != -1);

			if (!state.rept_stats_heading_displayed) {
			  cout << "#  "
					<< string(15, ' ') << "Time" << string(14, ' ')
					<< " |" << endl;
				cout << "#         Wall,       Usr,       Sys"
					<< " | State,    Remaining" << endl;

				state.rept_stats_heading_displayed = true;
			}
			cout << fixed
				<< "# " << setw(12) << setprecision(2) << td_start << ", "
				<< setw(9) << setprecision(2)
					<< double(resource_times.tms_utime) / ticks_per_sec << ", "
				<< setw(9) << setprecision(2)
					<< double(resource_times.tms_stime) / ticks_per_sec;

			cout << " | "
				<< setw(5) << state.nemonic(state.state).c_str() << ", "
				<< setw(12) << (state.permutations.size() - state.permutations_reported)
				<< endl;
			break;
		}
		state.prev_stat_time = current_time;
		cout.flush();
	}
}
