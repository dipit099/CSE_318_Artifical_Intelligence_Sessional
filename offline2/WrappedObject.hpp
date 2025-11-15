#ifndef WRAPPEDOBJECT_HPP
#define WRAPPEDOBJECT_HPP

class WrappedObject
{
public:
    double cutWeight;
    vector<bool> partitionX;
    vector<bool> partitionY;

    WrappedObject(double cutWeight, const vector<bool> &X, const vector<bool> &Y)
        : cutWeight(cutWeight), partitionX(X), partitionY(Y) {}

    // Helper function to convert vector<bool> to set<int> if needed
    set<int> getPartitionXSet() const
    {
        set<int> result;
        for (int i = 1; i < partitionX.size(); ++i)
        {
            if (partitionX[i])
                result.insert(i);
        }
        return result;
    }

    set<int> getPartitionYSet() const
    {
        set<int> result;
        for (int i = 1; i < partitionY.size(); ++i)
        {
            if (partitionY[i])
                result.insert(i);
        }
        return result;
    }

    // Print function for debugging
    void print() const
    {
        cout << "Cut Weight: " << cutWeight << endl;
        cout << "Partition X: ";
        for (int i = 1; i < partitionX.size(); ++i)
        {
            if (partitionX[i])
                cout << i << " ";
        }
        cout << "\nPartition Y: ";
        for (int i = 1; i < partitionY.size(); ++i)
        {
            if (partitionY[i])
                cout << i << " ";
        }
        cout << endl;
    }
};

#endif