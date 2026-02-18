#include "temperature_display.h"

Temperature_Display::Temperature_Display(QObject *parent)
    : QAbstractItemModel(parent)
{}

QVariant Temperature_Display::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
}

QModelIndex Temperature_Display::index(int row, int column, const QModelIndex &parent) const
{
    // FIXME: Implement me!
}

QModelIndex Temperature_Display::parent(const QModelIndex &index) const
{
    // FIXME: Implement me!
}

int Temperature_Display::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return 0;

    // FIXME: Implement me!
}

int Temperature_Display::columnCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return 0;

    // FIXME: Implement me!
}

QVariant Temperature_Display::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    // FIXME: Implement me!
    return QVariant();
}
