![Build workflow](https://github.com/alphawastaken/project1/actions/workflows/build.yml/badge.svg)

# Vamana Indexing: Filtered and Stitched Graphs

<a id="english"></a>

<a href="#english">🇬🇧 English</a>　|　<a href="#greek">🇬🇷 Ελληνικά</a>

A C++17 implementation of graph-based approximate nearest-neighbor indexing based on Vamana. The project explores standard Vamana alongside two variants for filtered vector search: **Filtered Vamana** and **Stitched Vamana**. It includes binary dataset and query readers, ground-truth generation, and test routines that compare search results with ground truth.

> Coursework for **ΑΝΑΠΤΥΞΗ ΛΟΓΙΣΜΙΚΟΥ ΓΙΑ ΠΛΗΡΟΦΟΡΙΑΚΑ ΣΥΣΤΗΜΑΤΑ** (Software Development for Information Systems), completed by two students at the Department of Informatics and Telecommunications, National and Kapodistrian University of Athens.

## Project at a glance

| Area | Details |
| --- | --- |
| Language | C++17 |
| Main techniques | Vamana indexing, greedy graph search, robust pruning, filtered search, stitched subgraphs |
| Parallelism | OpenMP compiler support and C++ thread support |
| Dataset | SIGMOD 2024 contest `dummy-data` subset |
| Configuration | `config.json` |
| Build and run | `make`, `make run`, `make test` |

## Contributors

| Contributor | Student ID | Contribution | Email |
| --- | --- | --- | --- |
| [Βαιος Παναγιωτου (Vaios Panagiotou)](https://github.com/Vaios-Panagiotou) | sdi2100133 | **Primary implementation contribution:** Stitched and Filtered Vamana, medoid calculation, and helper functions | sdi2100133@di.uoa.gr |
| [Γιωργος Σκουρας (Giorgos Skouras)](https://github.com/GioSkouras) | sdi2100172 | Greedy search, tests, and helper functions | sdi2100172@di.uoa.gr |

Vaios Panagiotou contributed the larger share of the implementation, taking responsibility for both major filtered-indexing variants and medoid calculation. Giorgos Skouras focused on greedy search and the test suite. The optimization work was done jointly, and the team worked in close, in-person collaboration throughout the project.

## Algorithms

### Standard Vamana

`VamanaIndexing` builds a navigable graph. It initializes graph connections and uses `GreedySearch` to find candidate neighbors, then applies `RobustPrune` to keep each node's connections within the configured degree limit `R` while retaining useful links.

### Filtered Vamana

`FilteredVamanaIndexing` builds an index that supports filter-aware searches. It uses filter-specific medoids and `FilteredGreedySearch` to find candidates, then applies `FilteredRobustPrune` to update graph connections. Search and pruning account for node filters; pruning also uses the distance factor `alpha` and the degree limit `R`. Unlike the standard Vamana flow described above, the filtered variant does not initialize random neighbors.

### Stitched Vamana

`StitchedVamanaIndexing` divides the initialized graph into filter-based subgraphs, builds and processes the subgraphs with the Vamana approach, and merges their connections into one stitched graph. It retains the relationships between nodes in the original graph and uses a separate stitched degree parameter.

## Architecture and implementation

### Core data structures

- **`Node`** stores a feature vector (`point`), a set of neighbor indices (`edges`), a filter value, and `prev_index`, the node's index in the original graph. The original index is used when stitching subgraphs. A `set<int>` prevents duplicate edges.
- **`Graph`** stores its nodes, maximum out-degree `R`, node count, vector dimension, and a mapping from filter values to node indices (`filters_to_points`).
- **`MultiGraph`** stores a vector of `Graph` subgraphs and provides `addSubgraph` to append one.

The graph and node structs separate graph-level properties from per-node vectors and edges. Vectors represent the point data and node collections; sets represent unique neighbor links.

### Key algorithms and helpers

| Function | Purpose |
| --- | --- |
| `FindMedoid` / `findMedoid_old` | Find a graph medoid (a node with low aggregate distance to the other nodes); `FindMedoid` supports filter-specific medoids. |
| `euclideanDistance` | Calculate Euclidean distance between vectors. |
| `Ran_permutation` | Generate a random permutation of indices from `0` to `n - 1`. |
| `GreedySearch` | Search the graph from a starting medoid for the nearest neighbors of a query. |
| `FilteredGreedySearch` | Perform greedy search using filter-aware candidate nodes and pruning to keep the candidate set bounded. |
| `RobustPrune` | Keep a useful set of graph connections, capped by `R`. |
| `FilteredRobustPrune` | Prune filter-aware connections using filter compatibility and the `alpha` distance criterion. |
| `buildFiltersToPoints` | Build the mapping from each filter to the indices of nodes carrying it, for faster filter-based lookup. |
| `modifyGraphWithRandomEdges` | Add random graph connections while respecting a maximum of `R` connections per node. |
| `precomputeQueryDistances`, `precomputebaseDistances`, `precomputeSingularQueryDistances` | Precompute query-to-node or base-vector distances to avoid repeating distance calculations. |

### Data and ground-truth utilities

- `ReadBin` reads binary base-vector data into 2D float vectors.
- `ReadQueryBin` reads binary query data and retains queries of type `0` or `1`.
- `ReadGroundTruthBinaryFile` reads expected neighbor lists from a binary ground-truth file.
- `GetGroundTruth` computes the `k` nearest neighbors for each query by Euclidean distance.
- `GetGroundTruthWithFilters` computes ground truth with filter constraints and can save the output in binary and text formats.
- `SaveGroundTruth` writes query counts, neighbor-list sizes, and neighbor indices to a binary file.
- `convertGroundTruthBinaryToText`, `convertBinaryToText`, and `printDummyData` are inspection helpers for ground-truth, vector, and dummy-query data.

### Evaluation

`testVamanaIndexing` and `testStichedVamanaIndexing` evaluate the Filtered Vamana and Stitched Vamana search routines. They compare approximate neighbors with generated or loaded ground truth and use parameters such as `R`, `L`, `alpha`, and `k` to assess accuracy and performance. The test routines are in `src/tests.cpp`.

## Data

The data comes from the [SIGMOD 2024 contest dataset](https://transactional.blog/sigmod-contest/2024). This project uses its smaller `dummy-data` subset for faster development and testing. The repository includes:

- `data/dummy-data.bin` and `data/dummy-data.txt` — base data in binary and text form.
- `data/dummy-queries.bin` — query data.
- `data/ground_truth.bin` and `data/ground_truth_filtered.bin` — ground-truth neighbors.

## Configuration

Edit `config.json` to select the data files and algorithm parameters. The checked-in example contains:

| Key | Example | Meaning |
| --- | ---: | --- |
| `R` | 20 | Graph neighbor limit. |
| `L` | 200 | Search list size. |
| `alpha` | 1.1 | Robust-pruning distance factor. |
| `K` | 100 | Number of neighbors used for search/evaluation. |
| `R_STICHED` | 30 | Degree parameter for the stitched graph. |
| `source_file` | `dummy-data.bin` | Base-data file. |
| `query_file` | `dummy-queries.bin` | Query file. |
| `gt_file` | `ground_truth_filtered.bin` | Ground-truth file. |
| `OnlyStiched`, `onlyFiltered`, `Both` | `false`, `false`, `true` | Select which indexing paths to run. |
| `OnlyStiched_gt`, `onlyFiltered_gt` | `true`, `true` | Select ground-truth generation paths. |

## Build and run

Requirements: `g++`, GNU Make, C++17, OpenMP support, and Valgrind to run the test target. The Makefile compiles with optimization and warnings enabled (`-O3`, `-Wall`) and uses `-fopenmp`.

```bash
# Build the main executable
make

# Build and run the configured project
make run

# Build and run tests under Valgrind
make test

# Remove generated executables
make clean
```

Set the input filenames and run options in `config.json` before running. The test target invokes `valgrind --leak-check=full ./test`.

## Parallel processing

The project uses threads to speed up algorithm execution. Threads process subsets of the data or specific work such as neighbor search and graph updates, allowing parallel processing and improving performance, particularly on larger datasets. The build also enables OpenMP with `-fopenmp`.

## Repository layout

```text
include/
  main.hpp                 Core data structures and function declarations
  acutest.hpp              Test framework
  json.hpp                 JSON support for configuration
src/
  main.cpp                 Program entry point and data/config utilities
  Functions.cpp            Shared data and helper functions
  medoid.cpp               Medoid calculation
  vamana.cpp               Standard Vamana indexing
  GreedySearch.cpp         Greedy search
  GreedySearch_old.cpp     Earlier greedy-search implementation
  RobustPrune.cpp          Standard robust pruning
  FilteredVamana.cpp       Filtered Vamana indexing
  FilteredRobust.cpp       Filtered robust pruning
  StichedVamana.cpp        Stitched Vamana indexing
  tests.cpp                Indexing and search tests
data/                      Dummy dataset, queries, and ground truth
config.json                Runtime parameters and input selection
Makefile                   Build, run, test, and clean targets
Project_Παρουσιαση.pdf     Project presentation
```

---

<a id="greek"></a>

# Ελληνικά: Vamana Indexing — Filtered και Stitched Γράφοι

![Κατάσταση build](https://github.com/alphawastaken/project1/actions/workflows/build.yml/badge.svg)

Υλοποίηση σε C++17 για κατασκευή ευρετηρίων προσεγγιστικών πλησιέστερων γειτόνων με γράφους, βασισμένη στον αλγόριθμο Vamana. Το project περιλαμβάνει την τυπική Vamana και τις παραλλαγές **Filtered Vamana** και **Stitched Vamana**, ανάγνωση δυαδικών δεδομένων και queries, παραγωγή ground truth και δοκιμές σύγκρισης των αποτελεσμάτων με το ground truth.

> Εργασία για το μάθημα **ΑΝΑΠΤΥΞΗ ΛΟΓΙΣΜΙΚΟΥ ΓΙΑ ΠΛΗΡΟΦΟΡΙΑΚΑ ΣΥΣΤΗΜΑΤΑ**, από δύο φοιτητές του Τμήματος Πληροφορικής και Τηλεπικοινωνιών του Εθνικού και Καποδιστριακού Πανεπιστημίου Αθηνών.

## Με μια ματιά

| Πεδίο | Πληροφορίες |
| --- | --- |
| Γλώσσα | C++17 |
| Τεχνικές | Vamana indexing, greedy graph search, robust pruning, filtered search, stitched υπογράφοι |
| Παράλληλη επεξεργασία | Υποστήριξη OpenMP κατά τη μεταγλώττιση και χρήση C++ threads |
| Δεδομένα | Υποσύνολο `dummy-data` του διαγωνισμού SIGMOD 2024 |
| Ρυθμίσεις | `config.json` |
| Build και εκτέλεση | `make`, `make run`, `make test` |

## Συντελεστές

| Συντελεστής | Αριθμός μητρώου | Συνεισφορά | Email |
| --- | --- | --- | --- |
| [Βαιος Παναγιωτου (Vaios Panagiotou)](https://github.com/Vaios-Panagiotou) | sdi2100133 | **Κύρια συνεισφορά στην υλοποίηση:** Stitched και Filtered Vamana, υπολογισμός medoid και βοηθητικές συναρτήσεις | sdi2100133@di.uoa.gr |
| [Γιωργος Σκουρας (Giorgos Skouras)](https://github.com/GioSkouras) | sdi2100172 | Greedy search, δοκιμές και βοηθητικές συναρτήσεις | sdi2100172@di.uoa.gr |

Ο Βαιος Παναγιωτου είχε τη μεγαλύτερη συνεισφορά στην υλοποίηση, αναλαμβάνοντας τις δύο βασικές παραλλαγές filtered indexing και τον υπολογισμό medoid. Ο Γιωργος Σκουρας επικεντρώθηκε στο greedy search και στα unit tests. Η βελτιστοποίηση έγινε από κοινού και τα μέλη της ομάδας συνεργάστηκαν στενά και διά ζώσης σε όλη τη διάρκεια της εργασίας.

## Αλγόριθμοι

### Τυπική Vamana

Η `VamanaIndexing` κατασκευάζει έναν γράφο αναζήτησης. Αρχικοποιεί τις συνδέσεις του γράφου, χρησιμοποιεί την `GreedySearch` για να βρει υποψήφιους γείτονες και εφαρμόζει την `RobustPrune`, ώστε να διατηρεί χρήσιμες συνδέσεις και να περιορίζει τον αριθμό τους στο `R`.

### Filtered Vamana

Η `FilteredVamanaIndexing` κατασκευάζει ευρετήριο για αναζητήσεις με φίλτρα. Χρησιμοποιεί medoids ανά φίλτρο και την `FilteredGreedySearch` για την εύρεση υποψηφίων και στη συνέχεια ενημερώνει τις συνδέσεις με την `FilteredRobustPrune`. Η αναζήτηση και το pruning λαμβάνουν υπόψη τα φίλτρα των κόμβων· το pruning χρησιμοποιεί επίσης τον παράγοντα απόστασης `alpha` και το όριο βαθμού `R`. Σε αυτή την παραλλαγή δεν γίνεται αρχικοποίηση τυχαίων γειτόνων.

### Stitched Vamana

Η `StitchedVamanaIndexing` χωρίζει τον αρχικοποιημένο γράφο σε υπογράφους με βάση τα φίλτρα, επεξεργάζεται κάθε υπογράφο με τη μέθοδο Vamana και στη συνέχεια ενώνει τους υπογράφους σε έναν ενιαίο γράφο. Διατηρεί τις αντιστοιχίες των κόμβων προς τον αρχικό γράφο και χρησιμοποιεί ξεχωριστή παράμετρο βαθμού για τον stitched γράφο.

## Αρχιτεκτονική και υλοποίηση

### Βασικές δομές δεδομένων

- **`Node`**: Περιέχει το διάνυσμα χαρακτηριστικών (`point`), ένα σύνολο δεικτών γειτόνων (`edges`), την τιμή του φίλτρου και το `prev_index`, δηλαδή τον δείκτη του κόμβου στον αρχικό γράφο. Το `prev_index` χρησιμοποιείται κατά τη δημιουργία του stitched γράφου. Το `set<int>` αποτρέπει διπλές ακμές.
- **`Graph`**: Περιέχει τους κόμβους, το μέγιστο πλήθος εξερχόμενων ακμών `R`, το πλήθος κόμβων, τη διάσταση των διανυσμάτων και την αντιστοίχιση φίλτρων προς δείκτες κόμβων (`filters_to_points`).
- **`MultiGraph`**: Περιέχει ένα διάνυσμα από υπογράφους τύπου `Graph` και παρέχει τη `addSubgraph` για την προσθήκη υπογράφου.

Οι δομές `Node` και `Graph` διαχωρίζουν τα στοιχεία κάθε κόμβου από τις ιδιότητες ολόκληρου του γράφου. Τα διανύσματα χρησιμοποιούνται για τα σημεία και τις συλλογές κόμβων, ενώ τα σύνολα διατηρούν μοναδικές συνδέσεις.

### Αλγόριθμοι και βοηθητικές συναρτήσεις

| Συνάρτηση | Περιγραφή |
| --- | --- |
| `FindMedoid` / `findMedoid_old` | Υπολογίζουν medoid γράφου, δηλαδή κόμβο με μικρή συνολική απόσταση από τους υπόλοιπους. Η `FindMedoid` υποστηρίζει medoids ανά φίλτρο. |
| `euclideanDistance` | Υπολογίζει την ευκλείδεια απόσταση μεταξύ δύο διανυσμάτων. |
| `Ran_permutation` | Δημιουργεί τυχαία μετάθεση των αριθμών από `0` έως `n - 1`. |
| `GreedySearch` | Αναζητά τους πλησιέστερους γείτονες ενός query στον γράφο, ξεκινώντας από medoid. |
| `FilteredGreedySearch` | Εκτελεί greedy search με βάση φίλτρα. Επεκτείνει το σύνολο υποψηφίων και εφαρμόζει pruning ώστε το μέγεθός του να παραμένει περιορισμένο. |
| `RobustPrune` | Κρατά τις σημαντικές συνδέσεις κάθε κόμβου, με ανώτατο όριο το `R`. |
| `FilteredRobustPrune` | Κάνει pruning συνδέσεων με βάση τη συμβατότητα φίλτρων και το κριτήριο απόστασης με παράγοντα `alpha`. |
| `buildFiltersToPoints` | Κατασκευάζει αντιστοίχιση από κάθε φίλτρο στους κόμβους που το έχουν, για γρήγορη αναζήτηση βάσει φίλτρου. |
| `modifyGraphWithRandomEdges` | Προσθέτει τυχαίες συνδέσεις, διατηρώντας έως `R` συνδέσεις ανά κόμβο. |
| `precomputeQueryDistances`, `precomputebaseDistances`, `precomputeSingularQueryDistances` | Προϋπολογίζουν αποστάσεις query προς κόμβους ή αποστάσεις μεταξύ βασικών διανυσμάτων, ώστε να αποφεύγονται επαναλαμβανόμενοι υπολογισμοί. |

### Αρχεία, δεδομένα και ground truth

- Η `ReadBin` διαβάζει τα βασικά διανύσματα από δυαδικό αρχείο σε δισδιάστατο διάνυσμα τιμών `float`. Τα διανύσματα έχουν σταθερό μέγεθος και περιέχουν χαρακτηριστικά και μεταδεδομένα.
- Η `ReadQueryBin` διαβάζει queries από δυαδικό αρχείο και κρατά όσα έχουν τύπο `0` ή `1`.
- Η `ReadGroundTruthBinaryFile` διαβάζει τις αναμενόμενες λίστες γειτόνων από δυαδικό αρχείο ground truth.
- Η `GetGroundTruth` υπολογίζει τους `k` πλησιέστερους γείτονες κάθε query με βάση την ευκλείδεια απόσταση.
- Η `GetGroundTruthWithFilters` υπολογίζει ground truth με περιορισμούς φίλτρων και αποθηκεύει αποτελέσματα σε δυαδική και κειμενική μορφή.
- Η `SaveGroundTruth` αποθηκεύει σε δυαδικό αρχείο τον αριθμό queries, το μέγεθος της λίστας γειτόνων για κάθε query και τους δείκτες των γειτόνων.
- Οι `convertGroundTruthBinaryToText`, `convertBinaryToText` και `printDummyData` είναι βοηθητικές συναρτήσεις επιθεώρησης για ground truth, διανύσματα και dummy queries. Η πρώτη μετατρέπει το ground truth σε αρχείο κειμένου, η δεύτερη μετατρέπει τα περιεχόμενα δυαδικού αρχείου διανυσμάτων σε αναγνώσιμη μορφή και η τρίτη εκτυπώνει τα dummy δεδομένα.

### Αξιολόγηση

Οι `testVamanaIndexing` και `testStichedVamanaIndexing` ελέγχουν τις αναζητήσεις Filtered Vamana και Stitched Vamana. Συγκρίνουν τους προσεγγιστικούς γείτονες με ground truth που έχει δημιουργηθεί ή διαβαστεί από αρχείο. Χρησιμοποιούν παραμέτρους όπως `R`, `L`, `alpha` και `k` για την αξιολόγηση της ακρίβειας και της απόδοσης. Οι δοκιμές βρίσκονται στο `src/tests.cpp`.

## Δεδομένα

Τα δεδομένα προέρχονται από το [dataset του διαγωνισμού SIGMOD 2024](https://transactional.blog/sigmod-contest/2024). Χρησιμοποιείται το μικρότερο υποσύνολο `dummy-data` για ταχύτερη ανάπτυξη και δοκιμές. Στο repository περιλαμβάνονται:

- `data/dummy-data.bin` και `data/dummy-data.txt`: βασικά δεδομένα σε δυαδική και κειμενική μορφή.
- `data/dummy-queries.bin`: δεδομένα queries.
- `data/ground_truth.bin` και `data/ground_truth_filtered.bin`: δεδομένα ground truth.

## Ρυθμίσεις

Επεξεργαστείτε το `config.json` για να επιλέξετε αρχεία εισόδου και παραμέτρους αλγορίθμων. Το αρχείο που περιλαμβάνεται στο repository έχει τις εξής τιμές:

| Κλειδί | Παράδειγμα | Περιγραφή |
| --- | ---: | --- |
| `R` | 20 | Μέγιστος αριθμός γειτόνων ανά κόμβο. |
| `L` | 200 | Μέγεθος λίστας αναζήτησης. |
| `alpha` | 1.1 | Παράγοντας απόστασης για το robust pruning. |
| `K` | 100 | Πλήθος γειτόνων για αναζήτηση και αξιολόγηση. |
| `R_STICHED` | 30 | Παράμετρος βαθμού του stitched γράφου. |
| `source_file` | `dummy-data.bin` | Αρχείο βασικών δεδομένων. |
| `query_file` | `dummy-queries.bin` | Αρχείο queries. |
| `gt_file` | `ground_truth_filtered.bin` | Αρχείο ground truth. |
| `OnlyStiched`, `onlyFiltered`, `Both` | `false`, `false`, `true` | Επιλογή των διαδρομών indexing που θα εκτελεστούν. |
| `OnlyStiched_gt`, `onlyFiltered_gt` | `true`, `true` | Επιλογή των διαδρομών παραγωγής ground truth. |

## Μεταγλώττιση και εκτέλεση

Απαιτούνται `g++`, GNU Make, υποστήριξη C++17 και OpenMP. Το `make test` απαιτεί επίσης Valgrind. Το Makefile χρησιμοποιεί βελτιστοποίηση (`-O3`), προειδοποιήσεις (`-Wall`) και OpenMP (`-fopenmp`).

```bash
# Μεταγλώττιση του κύριου εκτελέσιμου
make

# Μεταγλώττιση και εκτέλεση με τις ρυθμίσεις του config.json
make run

# Μεταγλώττιση και εκτέλεση των δοκιμών με Valgrind
make test

# Διαγραφή των παραγόμενων εκτελέσιμων
make clean
```

Ορίστε τα ονόματα αρχείων και τις επιλογές εκτέλεσης στο `config.json` πριν από την εκτέλεση. Ο στόχος `test` εκτελεί την εντολή `valgrind --leak-check=full ./test`.

## Χρήση νημάτων

Για την επιτάχυνση των αλγορίθμων χρησιμοποιούνται νήματα. Κάθε νήμα επεξεργάζεται υποσύνολο δεδομένων ή εργασία όπως αναζήτηση γειτόνων και ενημέρωση του γράφου. Η παράλληλη επεξεργασία βελτιώνει την απόδοση, ειδικά σε μεγαλύτερα σύνολα δεδομένων. Η μεταγλώττιση ενεργοποιεί επίσης την υποστήριξη OpenMP με `-fopenmp`.

## Δομή repository

```text
include/
  main.hpp                 Βασικές δομές δεδομένων και δηλώσεις συναρτήσεων
  acutest.hpp              Πλαίσιο δοκιμών
  json.hpp                 Υποστήριξη JSON για τις ρυθμίσεις
src/
  main.cpp                 Κύριο σημείο εκκίνησης και βοηθητικές λειτουργίες δεδομένων/config
  Functions.cpp            Κοινές συναρτήσεις δεδομένων και βοηθητικά εργαλεία
  medoid.cpp               Υπολογισμός medoid
  vamana.cpp               Τυπικό Vamana indexing
  GreedySearch.cpp         Greedy search
  GreedySearch_old.cpp     Παλαιότερη υλοποίηση greedy search
  RobustPrune.cpp          Τυπικό robust pruning
  FilteredVamana.cpp       Filtered Vamana indexing
  FilteredRobust.cpp       Filtered robust pruning
  StichedVamana.cpp        Stitched Vamana indexing
  tests.cpp                Δοκιμές indexing και αναζήτησης
data/                      Dummy dataset, queries και ground truth
config.json                Παράμετροι εκτέλεσης και επιλογή αρχείων
Makefile                   Στόχοι build, run, test και clean
Project_Παρουσιαση.pdf     Παρουσίαση του project
```
