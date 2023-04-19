#include "dds/dds.h"
#include "HelloWorldData.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* An array of one message (aka sample in dds terms) will be used. */
#define MAX_SAMPLES 1

int main (int argc, char ** argv)
{
  dds_entity_t participant;
  dds_entity_t topic;
  dds_entity_t reader;
  dds_entity_t builtin_reader;
  HelloWorldData_Msg *msg;
  dds_builtintopic_participant_t *builtin_msg;
  void *samples[MAX_SAMPLES];
  void *builtin_samples[MAX_SAMPLES];
  dds_sample_info_t infos[MAX_SAMPLES];
  dds_sample_info_t builtin_infos[MAX_SAMPLES];
  dds_return_t rc;
  dds_return_t builtin_rc;
  dds_qos_t *qos;
  (void)argc;
  (void)argv;

  /* Create a Participant. */
  participant = dds_create_participant (DDS_DOMAIN_DEFAULT, NULL, NULL);
  if (participant < 0)
    DDS_FATAL("dds_create_participant: %s\n", dds_strretcode(-participant));

  /* Create a Topic. */
  topic = dds_create_topic (
    participant, &HelloWorldData_Msg_desc, "HelloWorldData_Msg", NULL, NULL);
  if (topic < 0)
    DDS_FATAL("dds_create_topic: %s\n", dds_strretcode(-topic));

  /* Create a reliable Reader. */
  qos = dds_create_qos ();
  dds_qset_reliability (qos, DDS_RELIABILITY_RELIABLE, DDS_SECS (10));
  reader = dds_create_reader (participant, topic, qos, NULL);
  if (reader < 0)
    DDS_FATAL("dds_create_reader: %s\n", dds_strretcode(-reader));
  dds_delete_qos(qos);

  // ! Create builtin topic reader to get DCPSParticipant infos.
  builtin_reader = dds_create_reader(
    participant, DDS_BUILTIN_TOPIC_DCPSPARTICIPANT, NULL, NULL);
  if (builtin_reader < 0) {
    DDS_FATAL("dds_create_reader[builtin_reader]: %s\n", dds_strretcode(-builtin_reader));
  }

  printf ("\n=== [Subscriber] Waiting for a sample ...\n");
  fflush (stdout);

  /* Initialize sample buffer, by pointing the void pointer within
   * the buffer array to a valid sample memory location. */
  samples[0] = HelloWorldData_Msg__alloc ();
  builtin_samples[0] = NULL;

  /* Poll until data has been read. */
  while (true)
  {
    /* Do the actual read.
     * The return value contains the number of read samples. */
    rc = dds_take (reader, samples, infos, MAX_SAMPLES, MAX_SAMPLES);
    if (rc < 0)
      DDS_FATAL("dds_take: %s\n", dds_strretcode(-rc));

    /* Check if we read some data and it is valid. */
    if ((rc > 0) && (infos[0].valid_data))
    {
      /* Print Message. */
      msg = (HelloWorldData_Msg*) samples[0];
      printf ("=== [Subscriber] Received : ");
      printf ("Message (%"PRId32", %s)\n", msg->userID, msg->message);
      fflush (stdout);
    }

    // ! builtin reader take.
    int i;
    ddsi_guid_t guid;
    builtin_rc = dds_take (builtin_reader, builtin_samples, builtin_infos, MAX_SAMPLES, MAX_SAMPLES);
    if (builtin_rc < 0)
      DDS_FATAL("dds_take: %s\n", dds_strretcode(-builtin_rc));

    if ((builtin_rc > 0))
    {

      for (i = 0; i < builtin_rc; i++) {
        if (builtin_infos[i].instance_state == DDS_NOT_ALIVE_DISPOSED_INSTANCE_STATE ||
            builtin_infos[i].valid_data) {
          builtin_msg = (dds_builtintopic_participant_t*) builtin_samples[i];
          printf ("=== [Builtin DataReader] Received %s: ",
            (builtin_infos[i].instance_state == DDS_NOT_ALIVE_DISPOSED_INSTANCE_STATE) ? "dispose" : "new/update");
          for (int j = 0; j < 16; j++) {
            printf ("%02x", ((builtin_msg->key).v)[j]);
          }
          printf ("\n");
          fflush (stdout);
        }
      }
    }
    dds_return_loan (builtin_reader, builtin_samples, builtin_rc);
    /* Polling sleep. */
    dds_sleepfor (DDS_MSECS (10));
  }

  /* Free the data location. */
  HelloWorldData_Msg_free (samples[0], DDS_FREE_ALL);

  /* Deleting the participant will delete all its children recursively as well. */
  rc = dds_delete (participant);
  if (rc != DDS_RETCODE_OK)
    DDS_FATAL("dds_delete: %s\n", dds_strretcode(-rc));

  return EXIT_SUCCESS;
}
