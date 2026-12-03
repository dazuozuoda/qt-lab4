#include "qwcomboboxdelegate.h"

#include <QComboBox>

QWComboBoxDelegate::QWComboBoxDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *QWComboBoxDelegate::createEditor(QWidget *parent,
                                          const QStyleOptionViewItem & /*option*/,
                                          const QModelIndex & /*index*/) const
{
    // 双击单元格时才创建编辑器，下拉框里的项就是 setItems() 设进来的
    QComboBox *editor = new QComboBox(parent);
    editor->addItems(m_items);
    return editor;
}

void QWComboBoxDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    // 把模型里的当前值放进下拉框，光标停在对应的那一项
    const QString value = index.model()->data(index, Qt::EditRole).toString();
    QComboBox *comboBox = static_cast<QComboBox *>(editor);
    const int pos = comboBox->findText(value);
    if (pos >= 0)
        comboBox->setCurrentIndex(pos);
}

void QWComboBoxDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                      const QModelIndex &index) const
{
    // 编辑完把下拉框选中的文字写回模型
    QComboBox *comboBox = static_cast<QComboBox *>(editor);
    model->setData(index, comboBox->currentText(), Qt::EditRole);
}

void QWComboBoxDelegate::updateEditorGeometry(QWidget *editor,
                                              const QStyleOptionViewItem &option,
                                              const QModelIndex & /*index*/) const
{
    editor->setGeometry(option.rect);
}
