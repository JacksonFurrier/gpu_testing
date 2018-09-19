
#!/usr/bin/env python2
# -*- coding: utf-8 -*-

import sys
import re
import os
import subprocess
import json
import traceback


environ = {
    "CI_COMMIT_BEFORE_SHA": "",
    "CI_COMMIT_DESCRIPTION": "",
    "CI_COMMIT_REF_NAME": "",
    "CI_COMMIT_SHA": "",
    "CI_COMMIT_TITLE": "",
    "CI_JOB_NAME": "",
    "CI_JOB_URL": "",
    "CI_PROJECT_URL": ""  # it may not set
}
environ.update(os.environ)

users = {}


def get_user(email):
    if email in users:
        return users[email]

    payload = {
        "email": email,
        "token": environ["SLACK_SANDWORM_TOKEN"]
    }

    try:
        output = subprocess.check_output(
            ["curl", "-s", "https://slack.com/api/users.lookupByEmail", "-XPUT", '-d' + '&'.join(k+'='+payload[k] for k in payload)])
    except subprocess.CalledProcessError as e:
        raise Exception(email, e)

    try:
        res = json.loads(output, encoding="utf-8")
        if not res["ok"] and 'user' not in res:
            raise Exception(res)
        users[email] = res['user']
        return users[email]
    except Exception as e:
        raise Exception(output, e)


def get_git_history():
    try:
        output = subprocess.check_output(
            ["git", "log", '--pretty=format:{"email":"%ce", "date":"%cd", "subject":"%s", "body":"%b", "commit":"%H"},', environ["CI_COMMIT_BEFORE_SHA"] + '..' + environ['CI_COMMIT_SHA']])
        output = " [" + output.strip("\r\n,\t ") + ']'
        return json.loads(output, encoding="utf-8")
    except subprocess.CalledProcessError as e:
        print("Warning: '" + str(e) +
              "'. It maybe becasue a commit was '--amend'-ed.")
        return []


def report_self_error(error):
    print("Slack notifer script Exception! " + str(error) if error else "")
    try:
        try:
            print(str(error))
            print(traceback.format_exc())
            payload = {
                "channel": "@mate.pek",
                "text": str(":biohazard_sign: Slack notifer script Exception!") + str(("\n" + str(error) if error else "") + "\n" + traceback.format_exc())
            }
            print(subprocess.check_output(
                ["curl", "-X", "POST", "--data-urlencode", "payload=" + json.dumps(payload, ensure_ascii=True), environ["SLACK_WEBHOOK"]]))
        except:
            print(subprocess.check_output(
                ["curl", "-X", "POST", "--data-urlencode", 'payload={"channel":"@mate.pek", "text": ":biohazard_sign: Slack notifer script: Unknown error."}', environ["SLACK_WEBHOOK"]]))
            print(traceback.format_exc())
    except:
        pass


def send_message():
    user = get_user(email=environ["GITLAB_USER_EMAIL"])
    history = get_git_history()

    channels_to = set(["@{name}".format(**user)])  # pusher

    payload = {
        "unfurl_links": False,
        "attachments": []
    }

    if len(history) > 0:
        assert(str(history[0]['commit']) == str(environ['CI_COMMIT_SHA']))
        is_first_commit = True
        for h in history[:20]:
            user = get_user(h['email'])
            channels_to.add("@{name}".format(**user))
            try:
                attachment = {
                    "color": "#D00000",
                    "fallback": "{subject}".format(**h),
                    "author_name": user["real_name"],
                    # "author_link": "http://flickr.com/bobby/".format(**environ),
                    "author_icon": user["profile"]["image_72"],
                    "title": "{subject}".format(**h),
                    "title_link": environ["CI_PROJECT_URL"] + '/commit/' + h["commit"],
                    "text": "{body}".format(**h)
                }
                if is_first_commit:
                    is_first_commit = False
                    attachment.update({
                        "fallback": "Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>".format(**environ),
                        "pretext": ":no_entry_sign: Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>\n"
                                    + "Commits are the following:".format(**environ),
                    })
                payload["attachments"].append(attachment)
            except Exception as e:
                raise Exception(e, user)
    else:  # --amend
        payload["attachments"].append({
            "color": "#D00000",
            "fallback": "Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>".format(**environ),
                        "pretext": ":no_entry_sign: Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>\nCommits are the following:".format(**environ),
                        "author_name": user["real_name"],
                        # "author_link": "http://flickr.com/bobby/".format(**environ),
                        "author_icon": user["profile"]["image_72"],
                        "title": "{CI_COMMIT_TITLE}".format(**environ),
                        "title_link": "{CI_PROJECT_URL}/commit/{CI_COMMIT_SHA}".format(**environ),
                        "text": "{CI_COMMIT_DESCRIPTION}".format(**environ)
        })

    for channel in channels_to:
        payload["channel"] = channel
        formatted_payload = "payload=" + json.dumps(payload, ensure_ascii=True)
        print("send_message curl result: ")
        print(subprocess.check_output(
            ["curl", "-X", "POST", "--data-urlencode", formatted_payload, environ["SLACK_WEBHOOK"]]))


if __name__ == '__main__':
    try:
        send_message()
    except Exception as e:
        report_self_error(e)
    except:
        report_self_error(None)
