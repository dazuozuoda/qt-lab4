#ifndef QWCOMBOBOXDELEGATE_H
#define QWCOMBOBOXDELEGATE_H

#include <QStringList>
#include <QStyledItemDelegate>

/**
 * 下拉框数据代理：让 TableView 的某一列在编辑时变成 QComboBox。
 * （教材第 11 章的自定义代理示例，用来演示"视图 - 模型 - 代理"里的代理）
 */
class QWComboBoxDelegate : public QStyledItemDelegate
{
    Q_OBJECT

public:
    explicit QWComboBoxDelegate(QObject *parent = nullptr);

    void setItems(const QStringList &items) { m_items = items; }
    QStringList items() const { return m_items; }

    QWidget *createEditor(QWidget *parent,
                          const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    void setEditorData(QWidget *editor, const QModelIndex &index) const override;

    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override;

    void updateEditorGeometry(QWidget *editor,
                              const QStyleOptionViewItem &option,
                              const QModelIndex &index) const override;

private:
    QStringList m_items;
};

#endif // QWCOMBOBOXDELEGATE_H
