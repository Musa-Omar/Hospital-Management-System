#ifndef STORAGE_H
#define STORAGE_H

// ==========================================
// Storage.h — Generic template container 
// ==========================================

template <typename T>
class Storage
{
private:
    T   data[100];
    int count;

public:
    Storage() : count(0) {}

    // Add an element (returns false if full)
    bool add(const T& item)
    {
        if (count >= 100) return false;
        data[count++] = item;
        return true;
    }

    // Remove by ID (shifts elements left)
    bool removeById(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (data[i].getId() == id)
            {
                for (int j = i; j < count - 1; j++)
                    data[j] = data[j + 1];
                count--;
                return true;
            }
        }
        return false;
    }

    // Find by ID — returns pointer or nullptr
    T* findById(int id)
    {
        for (int i = 0; i < count; i++)
            if (data[i].getId() == id) return &data[i];
        return nullptr;
    }

    // Const version
    const T* findById(int id) const
    {
        for (int i = 0; i < count; i++)
            if (data[i].getId() == id) return &data[i];
        return nullptr;
    }

    // Get element by index
    T& get(int index) { return data[index]; }
    const T& get(int index) const { return data[index]; }

    // Size
    int size() const { return count; }

    // Clear all
    void clear() { count = 0; }

    // Get max ID (returns 0 if empty)
    int maxId() const
    {
        int mx = 0;
        for (int i = 0; i < count; i++)
            if (data[i].getId() > mx) mx = data[i].getId();
        return mx;
    }
};

#endif // STORAGE_H