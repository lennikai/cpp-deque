#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "algo.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QIntValidator>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ui->txt_size->setValidator(new QIntValidator(0, 1000, this));

    ApplyModel();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::ApplyModel() {
    const auto& deq = deque_model_.items;
    const auto iter = deque_model_.iterator;

    ui->list_widget->clear();

    ui->btn_pop_back->setDisabled(deq.empty());
    ui->btn_pop_front->setDisabled(deq.empty());

    ui->txt_size->setText(QString::number(deq.size()));

    for (int i = 0; i < static_cast<int>(deq.size()); ++i) {
        ui->list_widget->addItem(QString::number(i) + ": " + QString::fromStdString(deq[i]));
    }
    ui->list_widget->addItem("end");

    deque_model_.iterator = iter;
    ApplyIterator();
}

void MainWindow::ApplyIterator() {
    int cur_row = std::distance(deque_model_.items.begin(), deque_model_.iterator);
    ui->list_widget->setCurrentRow(cur_row);

    bool is_begin = deque_model_.items.begin() == deque_model_.iterator;
    bool is_end = deque_model_.items.end() == deque_model_.iterator;
    ui->btn_edit->setDisabled(is_end);
    ui->btn_erase->setDisabled(is_end);
    ui->btn_inc_iterator->setDisabled(is_end);
    ui->btn_dec_iterator->setDisabled(is_begin);

    if (is_end) {
        ui->txt_elem_content->clear();
    } else {
        ui->txt_elem_content->setText(QString::fromStdString(*deque_model_.iterator));
    }

}

void MainWindow::on_list_widget_currentRowChanged(int currentRow) {
    if (currentRow < 0) { return; }

    deque_model_.iterator = deque_model_.items.begin() + currentRow;
    ApplyIterator();
}

void MainWindow::on_btn_edit_clicked() {
    if (deque_model_.iterator == deque_model_.items.end()) { return; }

    *deque_model_.iterator = ui->txt_elem_content->text().toStdString();
    ApplyModel();
}

void MainWindow::on_btn_find_clicked() {
    auto& deq = deque_model_.items;
    deque_model_.iterator = std::find(deq.begin(), deq.end(),
                                       ui->txt_elem_content->text().toStdString());
    ApplyIterator();
}

void MainWindow::on_btn_count_clicked() {
    const auto& deq = deque_model_.items;
    int count = std::count(deq.begin(), deq.end(), ui->le_count->text().toStdString());
    ui->lbl_count->setText(QString::number(count));
}

void MainWindow::on_btn_pop_front_clicked() {
    if (!deque_model_.items.empty()) {
        deque_model_.items.pop_front();
    }

    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_push_front_clicked() {
    deque_model_.items.push_front((ui->txt_elem_content->text()).toStdString());
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_pop_back_clicked() {
    if (!deque_model_.items.empty()) {
        deque_model_.items.pop_back();
    }

    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_push_back_clicked() {
    deque_model_.items.push_back((ui->txt_elem_content->text()).toStdString());
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_clear_clicked() {
    deque_model_.items.clear();
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_min_element_clicked() {
    deque_model_.iterator = std::min_element(deque_model_.items.begin(),
                                             deque_model_.items.end());
    ApplyIterator();
}

void MainWindow::on_btn_max_element_clicked() {
    deque_model_.iterator = std::max_element(deque_model_.items.begin(),
                                             deque_model_.items.end());
    ApplyIterator();
}

void MainWindow::on_btn_merge_sort_clicked() {
    auto comparator = [](const std::string& a, const std::string& b) {
        return QString::compare(
                   QString::fromStdString(a),
                   QString::fromStdString(b),
                   Qt::CaseSensitive) < 0;
    };

    deque_model_.items = MergeSort(deque_model_.items, comparator);
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_merge_sOrT_clicked() {
    auto comparator = [](const std::string& a, const std::string& b) {
        return QString::compare(
                   QString::fromStdString(a),
                   QString::fromStdString(b),
                   Qt::CaseInsensitive) < 0;
    };

    deque_model_.items = MergeSort(deque_model_.items, comparator);
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::SetRandomGen(const std::mt19937& random_gen) {
    random_gen_ = random_gen;
}

void MainWindow::on_btn_shuffle_clicked() {
    std::shuffle(deque_model_.items.begin(), deque_model_.items.end(), random_gen_);
    ApplyModel();
}

void MainWindow::on_btn_lower_bound_clicked() {
    auto& deq = deque_model_.items;
    if (!std::is_sorted(deq.begin(), deq.end())) {
        return;
    }

    deque_model_.iterator = std::lower_bound(deq.begin(), deq.end(),
                            ui->txt_elem_content->text().toStdString());

    ApplyIterator();
}

void MainWindow::on_btn_upper_bound_clicked() {
    auto& deq = deque_model_.items;
    if (!std::is_sorted(deq.begin(), deq.end())) {
        return;
    }

    deque_model_.iterator = std::upper_bound(deq.begin(), deq.end(),
                                             ui->txt_elem_content->text().toStdString());

    ApplyIterator();
}

void MainWindow::on_btn_unique_clicked() {
    auto& deq = deque_model_.items;
    if (!std::is_sorted(deq.begin(), deq.end())) { return; }

    auto new_end = std::unique(deq.begin(), deq.end());
    if (new_end != deq.end()) {
        if (deque_model_.iterator >= new_end) {
            deq.erase(new_end, deq.end());
            deque_model_.iterator = deq.begin();
        } else {
            deq.erase(new_end, deq.end());
        }
    }

    ApplyModel();
}

void MainWindow::on_btn_reverse_clicked() {
    std::reverse(deque_model_.items.begin(), deque_model_.items.end());
    ApplyModel();
}

void MainWindow::on_btn_erase_clicked() {
    if (deque_model_.iterator == deque_model_.items.end()) { return; }

    deque_model_.items.erase(deque_model_.iterator);
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_insert_clicked() {
    deque_model_.items.insert(deque_model_.iterator,
                              ui->txt_elem_content->text().toStdString());
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_dec_iterator_clicked() {
    if (deque_model_.iterator == deque_model_.items.begin()) { return; }

    deque_model_.iterator--;
    ApplyIterator();
}

void MainWindow::on_btn_inc_iterator_clicked() {
    if (deque_model_.iterator == deque_model_.items.end()) { return; }

    deque_model_.iterator++;
    ApplyIterator();
}

void MainWindow::on_btn_begin_clicked() {
    deque_model_.iterator = deque_model_.items.begin();
    ApplyIterator();
}

void MainWindow::on_btn_end_clicked() {
    deque_model_.iterator = deque_model_.items.end();
    ApplyIterator();
}

void MainWindow::on_btn_tea_clicked() {
    static std::deque<std::string> tea {
        "Чай Лунцзин",
        "Эрл Грей",
        "Сенча",
        "Пуэр",
        "Дарджилинг",
        "Ассам",
        "Матча",
        "Ганпаудер",
        "Оолонг",
        "Лапсанг Сушонг"
    };

    deque_model_.items = tea;
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_cakes_clicked() {
    static std::deque<std::string> cakes {
        "Красный бархат",
        "Наполеон",
        "Медовик",
        "Тирамису",
        "Прага",
        "Чизкейк",
        "Захер",
        "Эстерхази",
        "Морковный торт",
        "Чёрный лес",
    };

    deque_model_.items = cakes;
    deque_model_.iterator = deque_model_.items.begin();
    ApplyModel();
}

void MainWindow::on_btn_resize_clicked() {
    if (ui->txt_size->hasAcceptableInput()) {
        deque_model_.items.resize(ui->txt_size->text().toULongLong());
        deque_model_.iterator = deque_model_.items.begin();
        ApplyModel();
    }
}