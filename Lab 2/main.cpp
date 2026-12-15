#include <iostream>
#include <windows.h>
#include <conio.h>
#include <vector>

#include "Sources/point3D.hpp"
#include "Sources/vector3D.hpp"
#include "Sources/utils.hpp"

using namespace std;

template <typename type> void listObjects(const vector<type>& vec, bool listAddr = false) {
    if (vec.size() > 0) {
        for (int i = 0; i < vec.size(); i++) {
            if (listAddr) {cout << i << " | " << vec[i].repr() << " at: " << &vec[i] << "\n";}
            else {cout << i << " | " << vec[i].repr() << "\n";}
        }
    }
    else {cout << "Nothing to list \n";}
};

void pointSelector(vector<Point3D>& vec) {
    string opt;
    if (vec.size() == 0) {cout << "Add a point first\n\nPress any key to continue..." << endl; getch(); return;}
    while (true) {
        if (system("CLS")) {system("clear");}
        opt = utils::CInputManager("Select a point. Esc to quit\n>> ", regex("^\\d+$"), false, true);
        if (opt == "esc") {return;}

        int optInt = stoi(opt);
        if (optInt > vec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); continue;}

        Point3D& pnt = vec[optInt];
        while (true) {
            if (system("CLS")) {system("clear");}
            cout << "selected Point: " << optInt << " | " << pnt.repr() << "\n";
            string innerOpt = utils::CInputManager("What to do?. Esc to quit\n1. set X\n2. set Y\n3. set Z\n4. get distance to other point\n5. get origin\n6. list points\n", regex("^\\d+$"), true, false);
            if (innerOpt == "esc") {break;}

            int innerOptInt = stoi(innerOpt);
            switch (innerOptInt) {
                case 1: {
                    string xStr = utils::CInputManager("\ninput new x coordinate. Esc to quit\n>> ", regex("^\\d+(.\\d+)?+$"), false, true);
                    if (xStr == "esc") {break;}
                    pnt.setX(stod(xStr));
                    break;
                }
                case 2: {
                    string yStr = utils::CInputManager("\ninput new y coordinate. Esc to quit\n>> ", regex("^\\d+(.\\d+)?+$"), false, true);
                    if (yStr == "esc") {break;}
                    pnt.setY(stod(yStr));
                    break;
                }
                case 3: {
                    string zStr = utils::CInputManager("\ninput new z coordinate. Esc to quit\n>> ", regex("^\\d+(.\\d+)?+$"), false, true);
                    if (zStr == "esc") {break;}
                    pnt.setZ(stod(zStr));
                    break;
                }
                case 4: {
                    string otherInd = utils::CInputManager("\nSelect other point. Esc to quit\n>> ", regex("^\\d+$"), false, true);
                    if (otherInd == "esc") {cout << "\n"; break;}
                        
                    int otherIndInt = stoi(otherInd);
                    if (otherIndInt > vec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); break;}

                    Point3D& pnt2 = vec[otherIndInt];
                    cout << "Other point: " << pnt2.repr() <<  "\ndistance = " << pnt.distanceTo(pnt2) << endl; getch();

                    break;
                }
                case 5: cout << "\norigin: " << pnt.origin().repr() << endl << "\n\n Press any key to continue..." << endl; getch(); break;
                case 6: listObjects<Point3D>(vec); cout << "\nPress any key to continue..." << endl; getch(); break;
                default: break;
            }
        }
    }
}

void addPoints(vector<Point3D>& vec) {
    string mode = utils::CInputManager("How to add? Esc to quit\n1. From polar\n2. Empty\n3. Clone existing\n", regex("^\\d+$"), true, false);
    if (mode == "esc") {return;}
    
    switch(stoi(mode)) {
        case 1: {
            string opt = utils::CInputManager("\nInput radius and angles, separated by commas. Esc to quit\n>> ", regex("^\\d+(.\\d+)?,\\s*\\d+(.\\d+)?,\\s*\\d+(.\\d+)?$"), false, true);
            if (opt == "esc") {break;}

            int sepPos = opt.find(",");
            string rad = opt.substr(0, sepPos);
            string angles = opt.substr(sepPos+1);
            int i = 0;
            for (;i < angles.size() && std::isspace(angles[i]); i++) {}
            angles.erase(0, i);

            sepPos = angles.find(",");
            string thetaStr = angles.substr(0, sepPos);
            string phiStr = angles.substr(sepPos+1);

            i = 0;
            for (;i < phiStr.size() && std::isspace(phiStr[i]); i++) {}
            phiStr.erase(0, i);

            vec.push_back(Point3D::fromPolar(stod(rad), stod(thetaStr), stod(phiStr)));
            break;
        }
        case 2: {
            string opt = utils::CInputManager("\nHow many points to add? Esc to quit\n>> ", regex("^\\d+$"), false, true);
            if (opt == "esc") {break;}

            int optInt = stoi(opt);
            for (int i = 0; i < optInt; i++) {
                vec.push_back(Point3D(0, 0, 0));
            }

            break;   
        }
        case 3: {
            if (vec.size() == 0) {cout << "\nNothing to copy \n\nPress any key to continue..." << endl; getch(); break;}
            string opt = utils::CInputManager("\nSelect a point. Esc to quit\n>> ", regex("^\\d+$"), false, true);
            if (opt == "esc") {break;}

            int optInt = stoi(opt);
            if (optInt > vec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); break;}

            const Point3D& pnt = vec[optInt];
            vec.push_back(pnt.clone());

            break;
        }
        default: break;
    }
}

void calcDistance() {
    string pointStr;
    while (true) {
        pointStr = utils::CInputManager("input points as string, formated as: (x1,y1,z1); (x2,y2,z2). Esc to quit\n>> ", regex("^\\(\\d+(.\\d+)?,\\d+(.\\d+)?,\\d+(.\\d+)?\\);\\s*\\(\\d+(.\\d+)?,\\d+(.\\d+)?,\\d+(.\\d+)?\\)$"), false, true);
        if (pointStr == "esc") {break;}

        int sepPos = pointStr.find(";");
        string p1 = pointStr.substr(0, sepPos);
        string p2 = pointStr.substr(sepPos+1);
        int i = 0;
        for (;i < p2.size() && std::isspace(p2[i]); i++) {}
        p2.erase(0, i);

        int p1Sep = p1.find(",");
        double p1_x = stod(p1.substr(1, p1Sep));
        string p1_yz = p1.substr(p1Sep+1, p1.length()-1);

        p1Sep = p1_yz.find(",");
        double p1_y = stod(p1_yz.substr(1, p1Sep));
        double p1_z = stod(p1_yz.substr(p1Sep+1, p1_yz.length()-1));

        int p2Sep = p2.find(",");
        double p2_x = stod(p2.substr(1, p2Sep));
        string p2_yz = p2.substr(p2Sep+1, p2.length()-1);

        p2Sep = p2_yz.find(",");
        double p2_y = stod(p2_yz.substr(1, p2Sep));
        double p2_z = stod(p2_yz.substr(p2Sep+1, p2_yz.length()-1));


        cout << "Distance = " << Point3D::distanceBetween(tuple<double, double, double>(p1_x, p1_y, p1_z), tuple<double, double, double>(p2_x, p2_y, p2_z)) << "\n\n";
    }
}

void addVectors(vector<Vec3D>& vec, const vector<Point3D>& pointsVec) {
    string mode = utils::CInputManager("How to add? Esc to quit\n1. From 2 points\n2. As Empty\n", regex("^\\d+$"), true, false);
    if (mode == "esc") {return;}
    
    switch(stoi(mode)) {
        case 1: {
            if (pointsVec.size() < 2) {cout << "\nAdd at least 2 points first\n\nPress any key to continue..." << endl; getch(); return;}

            string idStr = utils::CInputManager("\ninput point id's, separated by comma. Vector goes from point 1 to point 2. Esc to quit\n>> ", regex("^\\d+,\\s*\\d+$"), false, true);
            if (idStr == "esc") {break;}

            int sepPos = idStr.find(",");
            string p1Str = idStr.substr(0, sepPos);
            string p2Str = idStr.substr(sepPos+1);
            int i = 0;
            for (;i < p2Str.size() && std::isspace(p2Str[i]); i++) {}
            p2Str.erase(0, i);

            int p1Id = stoi(p1Str); int p2Id = stoi(p2Str);

            if (p1Id > pointsVec.size() - 1 || p2Id > pointsVec.size() - 1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); break;}

            vec.push_back(Vec3D(pointsVec[p1Id], pointsVec[p2Id]));

            break;
        }
        case 2: {
            string opt = utils::CInputManager("How many vectors to add? Esc to quit\n>> ", regex("^\\d+$"), false, true);
            if (opt == "esc") {break;}

            int optInt = stoi(opt);
            for (int i = 0; i < optInt; i++) {
                vec.push_back(Vec3D(0, 0, 0));
            }

            break;   
        }
        default: break;
    }
}

void vectorIndexationShowcase(const Vec3D& vec) {
    string opt = utils::CInputManager("\n\nInput the key to be indexed. Esc to quit\n>> ", regex("^\\d+|\\S$"), false, true);
    if (opt == "esc") {return;}

    char idx;
    char begins = opt.at(0);
    if (opt.length() == 1 && (begins < 48 || begins > 57)) {idx = begins;}
    else {idx = stoi(opt);}

    bool flag = false;
    double val;
    try {val = vec[idx];}
    catch (const invalid_argument& err) {flag = true;}
    
    if (flag) {cout << "index out of range\n";}
    else {cout << "Value at index <" << opt << "> is: " << val << "\n";}

    cout << "\n--- For Loop Showcase ---\n";

    for (const double& val : vec) {
        cout << "val: " <<  val << "\n";
    }

}

void vectorOperationsShowcase(Vec3D v1, const Vec3D& v2, const double& scalar) {
    cout << "Vector 1: " << v1.repr() << "at: " << &v1;
    cout << "\nVector 2: " << v2.repr() << "at: " << &v2;
    cout << "\nScalar: " << scalar;

    cout << "\n\n--- Comparison operations ---\n";
    cout << "Vec1 == Vec2: " << (v1 == v2);
    cout << "\nVec1 != Vec2: " << (v1 != v2);
    cout << "\nVec1 < Vec2: " << (v1 < v2);
    cout << "\nVec1 > Vec2: " << (v1 > v2);
    cout << "\nVec1 <= Vec2: " << (v1 <= v2);
    cout << "\nVec1 >= Vec2: " << (v1 >= v2);

    cout << "\n\n--- math, vec & vec ---\n";
    cout << "Vec1 + Vec2: " << (v1 + v2).repr();
    cout << "\nVec1 - Vec2: " << (v1 - v2).repr();
    cout << "\nVec1 * Vec2: " << (v1 * v2).repr();
    cout << "\nVec1 / Vec2: " << (v1 / v2).repr();

    cout << "\n\n--- inplace math, vec & vec ---\n";
    v1 += v2;   
    cout << "Vec1 += Vec2: " << v1.repr() << " at: " << &v1;
    v1 -= (v2*2);
    cout << "\nVec1 -= Vec2: " << v1.repr() << " at: " << &v1;
    v1 += v2; v1 *= v2;
    cout << "\nVec1 *= Vec2: " << v1.repr() << " at: " << &v1;
    v1 /= (v2*v2);
    cout << "\nVec1 /= Vec2: " << v1.repr() << " at: " << &v1;
    v1 *= v2;

    cout << "\n\n--- math, vec & scalar ---\n";
    cout << "Vec1 + scalar: " << (v1 + scalar).repr();
    cout << "\nVec1 - scalar: " << (v1 - scalar).repr();
    cout << "\nVec1 * scalar: " << (v1 * scalar).repr();
    cout << "\nVec1 / scalar: " << (v1 / scalar).repr();

    cout << "\n\n--- inplace math, vec & scalar ---\n";
    v1 += scalar;
    cout << "Vec1 += scalar: " << v1.repr() << " at: " << &v1;
    v1 -= (scalar*2);
    cout << "\nVec1 -= scalar: " << v1.repr() << " at: " << &v1;
    v1 += scalar; v1 *= scalar;
    cout << "\nVec1 *= scalar: " << v1.repr() << " at: " << &v1;
    v1 /= (scalar*scalar);
    cout << "\nVec1 /= scalar: " << v1.repr() << " at: " << &v1;
    v1 *= scalar;

    cout << "\n\n--- math, scalar & vec ---\n";
    cout << "scalar + Vec1: " << (scalar + v1).repr();
    cout << "\nscalar - Vec1: " << (scalar - v1).repr();
    cout << "\nscalar * Vec1: " << (scalar * v1).repr();
    cout << "\nscalar / Vec1: " << (scalar / v1).repr();
}

void vectorSelector(vector<Vec3D>& vec3dVec) {
    string opt;
    if (vec3dVec.size() == 0) {cout << "Add a vector first\n\nPress any key to continue..." << endl; getch(); return;}
    while (true) {
        if (system("CLS")) {system("clear");}
        opt = utils::CInputManager("Select a vector. Esc to quit\n>> ", regex("^\\d+$"), false, true);
        if (opt == "esc") {return;}

        int optInt = stoi(opt);
        if (optInt > vec3dVec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); continue;}

        Vec3D& vec = vec3dVec[optInt];
        while (true) {
            if (system("CLS")) {system("clear");}
            cout << "selected vector: " << optInt << " | " << vec.repr() << "\n";
            string innerOpt = utils::CInputManager("What to do?. Esc to quit\n1. set X\n2. set Y\n3. set Z\n4. get length\n5. check coplanar and collinear\n6. get cross product\n7. list vectors\n8. operations showcase\n9. indexation showcase", regex("^\\d+$"), true, false);
            if (innerOpt == "esc") {break;}

            int innerOptInt = stoi(innerOpt);
            switch (innerOptInt) {
                case 1: {
                    string xStr = utils::CInputManager("\ninput new x coordinate. Esc to quit\n>> ", regex("^\\d+(.\\d+)?+$"), false, true);
                    if (xStr == "esc") {break;}
                    vec.setX(stod(xStr));
                    break;
                }
                case 2: {
                    string yStr = utils::CInputManager("\ninput new y coordinate. Esc to quit\n>> ", regex("^\\d+(.\\d+)?+$"), false, true);
                    if (yStr == "esc") {break;}
                    vec.setY(stod(yStr));
                    break;
                }
                case 3: {
                    string zStr = utils::CInputManager("\ninput new z coordinate. Esc to quit\n>> ", regex("^\\d+(.\\d+)?+$"), false, true);
                    if (zStr == "esc") {break;}
                    vec.setZ(stod(zStr));
                    break;
                }
                case 4: cout << "\nlength: " << vec.len() << "\n\n Press any key to continue..." << endl; getch(); break;
                case 5: {
                    if (vec3dVec.size() < 3) {cout << "\nAdd at least 3 vectors first\n\nPress any key to continue..." << endl; getch(); return;}

                    string idStr = utils::CInputManager("\ninput other vector's id's< separated by comma. Esc to quit\n>> ", regex("^\\d+,\\s*\\d+$"), false, true);
                    if (idStr == "esc") {break;}

                    int sepPos = idStr.find(',');
                    int id1 = stoi(idStr.substr(0, sepPos));

                    string id2Sub = idStr.substr(sepPos + 1);
                    int i = 0;
                    for (;i < id2Sub.size() && std::isspace(id2Sub[i]); i++) {}
                    id2Sub.erase(0, i);
                    int id2 = stoi(id2Sub);

                    if (id1 > vec3dVec.size()-1 || id2 > vec3dVec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); break;}

                    Vec3D& vec1 = vec3dVec[id1];
                    Vec3D& vec2 = vec3dVec[id2];

                    cout << "Vector 1: " << vec.repr();
                    cout << "\nVector 2: " << vec1.repr();
                    cout << "\nVector 3: " << vec2.repr();

                    Vec3D cross23 = vec1 ^ vec2;

                    if ((vec ^ vec1).len() == 0) {cout << "\nVectors 1 and 2 are collinear\n";}
                    else {cout << "\nVectors 1 and 2 aren't collinear\n";}

                    if ((vec ^ vec2).len() == 0) {cout << "\nVectors 1 and 3 are collinear\n";}
                    else {cout << "\nVectors 1 and 3 aren't collinear\n";}

                    if (cross23.len() == 0) {cout << "\nVectors 2 and 3 are collinear\n";}
                    else {cout << "\nVectors 2 and 3 aren't collinear\n";}

                    if (vec.dotProduct(cross23) == 0) {cout << "Vectors are coplanar";}
                    else {cout << "Vectors aren't coplanar";}
                };
                case 6: {
                    if (vec3dVec.size() < 2) {cout << "\nAdd at least 2 vectors first\n\nPress any key to continue..." << endl; getch(); return;}

                    string idStr = utils::CInputManager("\ninput other vector's id. Esc to quit\n>> ", regex("^\\d+$"), false, true);
                    if (idStr == "esc") {break;}

                    int id = stoi(idStr);
                    if (id > vec3dVec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); break;}

                    Vec3D result = vec ^ vec3dVec[id];

                    cout << "Cross product: " << result.repr() << "\n\nPress any key to continue..." << endl; getch();

                    break;
                }
                case 7: listObjects<Vec3D>(vec3dVec); cout << "\nPress any key to continue..." << endl; getch(); break;
                case 8: {
                    if (vec3dVec.size() < 2) {cout << "\nAdd at least 2 vectors first\n\nPress any key to continue..." << endl; getch(); return;}

                    string idStr = utils::CInputManager("\ninput other vector's id and scalar, separated by comma. Esc to quit\n>> ", regex("^\\d+,\\s*\\d+(.\\d+)?$"), false, true);
                    if (idStr == "esc") {break;}

                    int sepPos = idStr.find(',');

                    int id = stoi(idStr.substr(0, sepPos));
                    if (id > vec3dVec.size()-1) {cout << ">>> Bad Input <<< \n\nPress any key to continue..." << endl; getch(); break;}

                    double scalar = stod(idStr.substr(sepPos+1));

                    vectorOperationsShowcase(vec, vec3dVec[id], scalar);

                    cout << "\nPress any key to continue..." << endl; getch(); break;

                    break;
                }
                case 9: vectorIndexationShowcase(vec); cout << "\n\nPress any key to continue..." << endl; getch(); break;
                default: break;
            }
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    vector<Point3D> pointsVec = {};
    vector<Vec3D> vectorsVec = {};

    string option;
    while (true) {
        if (system("CLS")) {system("clear");}
        option = utils::CInputManager("What to do? Esc to quit\n1. List Objects\n2. Select a Point\n3. Select a Vector\n4. Add Points\n5. Add Vectors\n6. Calculate distance between points(static)\n7. Get Total Created Point Ammount\n", regex("^\\d+$"), true, false);
        if (option == "esc") {break;}

        if (system("CLS")) {system("clear");}

        int optInt = stoi(option);
        switch (optInt) {
            case 1: {
                cout << "--- points ---\n";
                listObjects<Point3D>(pointsVec);
                cout << "--- vectors ---\n";
                listObjects<Vec3D>(vectorsVec);

                cout << "\nPress any key to continue..." << endl; getch(); break;
            }
            case 2: pointSelector(pointsVec); break;
            case 3: vectorSelector(vectorsVec); break;
            case 4: addPoints(pointsVec); break;
            case 5: addVectors(vectorsVec, pointsVec); break;
            case 6: calcDistance(); break;
            case 7: cout << "Created Total = " << Point3D::getCreatedPointsTotal() << "\n\nPress any key to continue..." << endl; getch(); break;
            default: break;
        }
    }
    return 0;
}