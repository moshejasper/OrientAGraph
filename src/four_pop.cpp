/*
 * four_pop.cpp
 *
 *  Created on: Nov 1, 2011
 *      Author: pickrell
 */

#include <fstream>
#include <sstream>
#include <string>
#include <set>
#include <utility>
#include <iostream>

#include "GraphState2.h"
#include "PhyloPop_params.h"
#include "CmdLine.h"

using std::cout;
using std::cerr;
using std::string;
using std::pair;
using std::set;


void printopts(){
	cout << "\nfourpop v. 0.1\n";
	cout << "Options:\n";
	cout << "-i [file name] input file\n";
	cout << "-k [int] number of SNPs per block for estimation of standard errors (1)\n";
	cout << "-c [file name] file with quadruplets of population indices: i j k l per line (optional)\n";
	cout << "\n";
}

string infile;
string combofile;	// file with i j k combinations
int main(int argc, char *argv[])
{
	PhyloPop_params p;
    CCmdLine cmdline;
	if (cmdline.SplitLine(argc, argv) < 1){
		printopts();
		exit(1);
	}
    if (cmdline.HasSwitch("-i")) infile = cmdline.GetArgument("-i", 0).c_str();
    else{
     	printopts();
     	exit(1);
    }
    if (cmdline.HasSwitch("-k"))	p.window_size = atoi(cmdline.GetArgument("-k", 0).c_str());
	bool use_combo_file = false;
	if (cmdline.HasSwitch("-c")) {
		combofile = cmdline.GetArgument("-c", 0).c_str();
		use_combo_file = true;
	}
	CountData counts(infile.c_str(), &p);
	if (use_combo_file) {
		// Read specific i j k l quadruplets from file
		std::ifstream in (combofile.c_str());
		if (!in){
			cerr << "Error: could not open combination file " << combofile << "\n";
			return 1;
		}

		string line; 
		int i, j, k, l;
		while (std::getline(in, line)) {
			if (line.empty()) continue;
			std::istringstream iss(line);
			if (!(iss >> i >> j >> k >> l)) {
				// skip malformed lines
				continue;
			}

			set< pair<string, pair<double, double> > > f4 = 
				counts.calculate_f4(i, j, k, l);

			for (set< pair<string, pair<double, double> > >::iterator it = f4.begin(); it != f4.end(); ++it) {
				cout << it->first << " "
					 << it->second.first << " "
					 << it->second.second << " "
					 << it->second.first / it->second.second << "\n";
			}
		}
	}
	else {
		for (int i = 0; i < counts.npop; i++){
			for (int j = i+1; j < counts.npop; j++){
				for (int k = j+1; k < counts.npop; k++){
					for (int l = k+1; l < counts.npop; l++){
						set<pair<string, pair<double, double> > >  f4 = counts.calculate_f4(i, j, k, l);
						for (set<pair<string, pair<double, double> > >::iterator it = f4.begin(); it != f4.end(); it++){
							cout << it->first << " "<< it->second.first << " "<< it->second.second << " "<< it->second.first/ it->second.second  << "\n";

						}
					}
				}
			}
		}
	}
	return 0;
}

