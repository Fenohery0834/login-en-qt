#include "login.hpp"
#include "ui_login.h"
#include <QMessageBox>
#include <security/pam_appl.h>
#include <cstring>

login::login(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::login)
{
    ui->setupUi(this);
}

static int pam_conversation(int num_msg, const struct pam_message **msg,
                            struct pam_response **resp, void *appdata_ptr)
{
    const char *password = (const char *)appdata_ptr;
    *resp = (struct pam_response *)calloc(num_msg, sizeof(struct pam_response));
    for(int i = 0; i < num_msg; i++)
    {
        if(msg[i]->msg_style == PAM_PROMPT_ECHO_OFF)
        {
            (*resp)[i].resp = strdup(password);
        }
    }
    return PAM_SUCCESS;
}

bool verifierConnexion(const char *username, const char *password)
{
    struct pam_conv conv = { pam_conversation, (void *)password };
    pam_handle_t *pamh = nullptr;
    int result = pam_start("login", username, &conv, &pamh);
    if(result == PAM_SUCCESS)
        result = pam_authenticate(pamh, 0);
    pam_end(pamh, result);
    return result == PAM_SUCCESS;
}

login::~login()
{
    delete ui;
}

void login::on_buttonConnexion_clicked()
{
    QString username = ui->lineEditUsername->text();
    QString password = ui->lineEditPassword->text();

    if(verifierConnexion(username.toLocal8Bit().constData(),
                          password.toLocal8Bit().constData()))
    {
        QMessageBox::information(this, "Connexion", "Bienvenue " + username + " !");
    }
    else
    {
        QMessageBox::warning(this, "Erreur", "Nom d'utilisateur ou mot de passe incorrect !");
    }
}

void login::on_buttonRetour_clicked()
{
    this->close();
}

void login::on_buttonAfficherPassword_clicked()
{
    if(ui->buttonAfficherPassword->isChecked())
    {
        ui->lineEditPassword->setEchoMode(QLineEdit::Normal);
        ui->buttonAfficherPassword->setText("...");
    }
    else
    {
        ui->lineEditPassword->setEchoMode(QLineEdit::Password);
        ui->buttonAfficherPassword->setText("...");
    }
}
