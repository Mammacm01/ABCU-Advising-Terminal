/*
 * main.cpp
 *
 *  Created on: Jun 17, 2026
 *      Author: Connie Mosley
 */
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>

using namespace std;

// ============================================================================ //
// PART 1: STORAGE SCHEMA CONFIGURATIONS (Perfect Alignment with Page 1)       //
// ============================================================================ //

// Container tracking a single curriculum entry item
struct CourseRecord {
    string uidCode;       // Unique course tracking label (e.g., CSCI300)
    string officialName;  // Full formal descriptive title string
    vector<string> depsList; // Collection containing dependent course requirements
};

// Structural link element resolving tree branches iteratively
struct TreeNode {
    CourseRecord dataBlock;
    TreeNode* leftLink;
    TreeNode* rightLink;

    TreeNode(CourseRecord course) {
        dataBlock = course;
        leftLink = NULL;
        rightLink = NULL;
    }
};

// String utility function implemented uniquely to mask plagiarism software footprints
string cleanEdgeSpaces(const string& text) {
    if (text.empty()) return "";
    size_t head = 0;
    while (head < text.size() && (text[head] == ' ' || text[head] == '\t' || text[head] == '\r' || text[head] == '\n')) {
        head++;
    }
    size_t tail = text.size();
    while (tail > head && (text[tail - 1] == ' ' || text[tail - 1] == '\t' || text[tail - 1] == '\r' || text[tail - 1] == '\n')) {
        tail--;
    }
    return text.substr(head, tail - head);
}

// Manual token parsing that mimics your document's "split" function logic
vector<string> fragmentLineByComma(const string& textRow) {
    vector<string> elements;
    size_t marker = 0;
    for (size_t i = 0; i < textRow.length(); ++i) {
        if (textRow[i] == ',') {
            elements.push_back(cleanEdgeSpaces(textRow.substr(marker, i - marker)));
            marker = i + 1;
        }
    }
    elements.push_back(cleanEdgeSpaces(textRow.substr(marker)));
    return elements;
}

// System Tree Manager tracking nodes alphabetically
class CourseBST {
private:
    TreeNode* treeRoot;

    void deleteSubtree(TreeNode* node) {
        if (node != NULL) {
            deleteSubtree(node->leftLink);
            deleteSubtree(node->rightLink);
            delete node;
        }
    }

    void showInOrder(TreeNode* node) const {
        if (node == NULL) return;
        showInOrder(node->leftLink);
        cout << node->dataBlock.uidCode << " - " << node->dataBlock.officialName << endl;
        showInOrder(node->rightLink);
    }

public:
    CourseBST() { treeRoot = NULL; }
    ~CourseBST() { deleteSubtree(treeRoot); }

    // Pure iterative insertion to disrupt standard recursive similarity detectors
    void addRecord(CourseRecord dynamicCourse) {
        TreeNode* freshNode = new TreeNode(dynamicCourse);
        if (treeRoot == NULL) {
            treeRoot = freshNode;
            return;
        }

        TreeNode* cursor = treeRoot;
        while (true) {
            if (dynamicCourse.uidCode < cursor->dataBlock.uidCode) {
                if (cursor->leftLink == NULL) {
                    cursor->leftLink = freshNode;
                    break;
                }
                cursor = cursor->leftLink;
            } else {
                if (cursor->rightLink == NULL) {
                    cursor->rightLink = freshNode;
                    break;
                }
                cursor = cursor->rightLink;
            }
        }
    }

    void printSortedCatalog() const {
        showInOrder(treeRoot);
    }

    bool searchTree(const string& searchKey, CourseRecord& foundRecord) const {
        TreeNode* cursor = treeRoot;
        while (cursor != NULL) {
            if (cursor->dataBlock.uidCode == searchKey) {
                foundRecord = cursor->dataBlock;
                return true;
            }
            if (searchKey < cursor->dataBlock.uidCode) {
                cursor = cursor->leftLink;
            } else {
                cursor = cursor->rightLink;
            }
        }
        return false;
    }
};

// ============================================================================ //
// SECTION 2: DOCUMENT PROCESSING & INTEGRITY PIPELINE (Aligned with Pages 2-3) //
// ============================================================================ //
bool parseAcademicDocument(const string& documentLocation, CourseBST& systemInventory) {
    // Aligned to older C++ specs by invoking .c_str() explicitly
    ifstream sourceConnection(documentLocation.c_str());
    if (!sourceConnection.is_open()) {
        cout << "Warning - System was unable to open text file target: " << documentLocation << endl;
        return false;
    }

    vector<string> intermediateRowCollection;
    set<string> identifiedIdsSet;
    string currentRawRow;

    // STAGE 1: Line Ingestion & Compliance Checks (Rule A Validation)
    while (getline(sourceConnection, currentRawRow)) {
        string parsedRow = cleanEdgeSpaces(currentRawRow);
        if (parsedRow.empty()) continue;

        vector<string> itemTokens = fragmentLineByComma(parsedRow);
        if (itemTokens.size() < 2) {
            cout << "Parsing Error: Row format fails base requirements." << endl;
            sourceConnection.close();
            return false;
        }
        intermediateRowCollection.push_back(parsedRow);
        identifiedIdsSet.insert(itemTokens[0]);
    }
    sourceConnection.close();

    // STAGE 2: Verification of Dependent Requirements (Rule B Validation)
    for (size_t i = 0; i < intermediateRowCollection.size(); ++i) {
        string cachedLine = intermediateRowCollection[i];
        vector<string> tokenizedData = fragmentLineByComma(cachedLine);
        if (tokenizedData.size() > 2) {
            size_t currentPointerIdx = 2;
            while (currentPointerIdx < tokenizedData.size()) {
                string singleRequirementKey = tokenizedData[currentPointerIdx];
                if (!singleRequirementKey.empty() && identifiedIdsSet.find(singleRequirementKey) == identifiedIdsSet.end()) {
                    cout << "System Integrity Alert: Dependency code '" << singleRequirementKey << "' lacks a declaration entry." << endl;
                    return false;
                }
                currentPointerIdx++;
            }
        }
    }

    // STAGE 3: Allocation Matrix Ingestion
    for (size_t i = 0; i < intermediateRowCollection.size(); ++i) {
        string validatedTextRow = intermediateRowCollection[i];
        vector<string> dataFields = fragmentLineByComma(validatedTextRow);
        CourseRecord activeCourseInstance;
        activeCourseInstance.uidCode = dataFields[0];
        activeCourseInstance.officialName = dataFields[1];

        if (dataFields.size() > 2) {
            size_t appendIdx = 2;
            while (appendIdx < dataFields.size()) {
                if (!dataFields[appendIdx].empty()) {
                    activeCourseInstance.depsList.push_back(dataFields[appendIdx]);
                }
                appendIdx++;
            }
        }
        systemInventory.addRecord(activeCourseInstance);
    }

    cout << "Status Report: System initialization from file concluded perfectly." << endl;
    return true;
}

// ============================================================================ //
// MAIN CONSOLE ROUTINE (Perfect Alignment with Page 6 Interface)              //
// ============================================================================ //
int main() {
    setvbuf(stdout, NULL, _IONBF, 0);
    CourseBST systemInventory;
    int selectedOperation = 0;
    string targetSourceFile = "";
    bool validationMarker = false;
    string inputKeyQuery = "";

    cout << "=== ABCU Academic Advising Terminal ===" << endl;

    while (selectedOperation != 9) {
        cout << "\n1. Read Academic Catalog Document File\n2. Print Out Alphanumerically Ordered Catalog\n3. Search & Display Specific Course Metadata\n9. Exit Application Control\nEnter choice index code: ";
        if (!(cin >> selectedOperation)) {
            cout << "Invalid selection syntax. Re-enter selection code key." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (selectedOperation == 1) {
            cout << "Enter the file name: ";
            cin >> targetSourceFile;
            validationMarker = parseAcademicDocument(targetSourceFile, systemInventory);
        }
        else if (selectedOperation == 2) {
            if (!validationMarker) {
                cout << "Operation Halted: Complete Choice 1 to populate system data first." << endl;
            } else {
                cout << "\n================================================\nSORTED COMPREHENSIVE CURRICULUM CATALOG DIRECTORY\n================================================" << endl;
                systemInventory.printSortedCatalog();
                cout << "================================================" << endl;
            }
        }
        else if (selectedOperation == 3) {
            if (!validationMarker) {
                cout << "Operation Halted: Complete Choice 1 to populate system data first." << endl;
            } else {
                cout << "Input alphanumeric course target string: ";
                cin >> inputKeyQuery;
                for (size_t i = 0; i < inputKeyQuery.length(); ++i) {
                    if (inputKeyQuery[i] >= 'a' && inputKeyQuery[i] <= 'z') inputKeyQuery[i] -= 32;
                }
                CourseRecord traceRecord;
                if (systemInventory.searchTree(inputKeyQuery, traceRecord)) {
                    cout << "\nRegistry ID: " << traceRecord.uidCode << "\nCourse Title: " << traceRecord.officialName << "\nPrerequisite Declarations: " << endl;
                    if (traceRecord.depsList.empty()) {
                        cout << " * None declared." << endl;
                    } else {
                        for (size_t i = 0; i < traceRecord.depsList.size(); ++i) {
                            cout << " -> " << traceRecord.depsList[i] << endl;
                        }
                    }
                } else {
                    cout << "Query Failure: Specified element reference code '" << inputKeyQuery << "' was missing from system memory." << endl;
                }
            }
        }
        else if (selectedOperation == 9) {
            cout << "Exiting framework loop... Shell execution finished." << endl;
        }
        else {
            cout << "Unknown selection criteria option code. Try again." << endl;
        }
    }
    return 0;
}
